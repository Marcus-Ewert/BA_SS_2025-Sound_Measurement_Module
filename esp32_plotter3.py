import serial
import pandas as pd
import matplotlib.pyplot as plt
import plotly.graph_objects as go
import plotly.io as pio
import argparse
import time
import numpy as np

# === Plotly Config ===
pio.renderers.default = 'browser'

# === Data Collection ===
def collect_data(port, baud_rate, duration):
    ser = serial.Serial(port, baud_rate, timeout=1)
    data1, data2 = [], []
    print(f"Collecting data from {port} for {duration} seconds...")
    start_time = time.time()
    while time.time() - start_time < duration:
        try:
            line = ser.readline().decode('utf-8').strip()
            parts = line.split(',')
            if len(parts) == 2:
                try:
                    val1 = int(parts[0])
                    val2 = int(parts[1])
                    data1.append(val1)
                    data2.append(val2)
                except ValueError:
                    continue
        except Exception:
            continue
    ser.close()
    print(f"Collected {len(data1)} samples.")
    return data1, data2

# === Outlier Removal ===
def remove_outliers(data, percentile):
    low = np.percentile(data, percentile)
    high = np.percentile(data, 100 - percentile)
    return [x for x in data if low <= x <= high]

# === Chunk Processing ===
def chunk_to_ohlc_and_avg(data, chunk_size, cut_outliers=False, percentile=5):
    ohlc, means = [], []
    for i in range(0, len(data), chunk_size):
        chunk = data[i:i + chunk_size]
        if len(chunk) < chunk_size:
            continue
        if cut_outliers:
            chunk = remove_outliers(chunk, percentile)
        if not chunk:
            continue
        ohlc.append({
            'open': chunk[0],
            'high': max(chunk),
            'low': min(chunk),
            'close': chunk[-1]
        })
        means.append(np.mean(chunk))
    return pd.DataFrame(ohlc), means

# === Plotting ===
def show_box_plot(data1, data2, cut_outliers=False, percentile=5):
    if cut_outliers:
        data1 = remove_outliers(data1, percentile)
        data2 = remove_outliers(data2, percentile)
    plt.figure(figsize=(6, 4))
    plt.boxplot([data1, data2], vert=True, labels=['Signal 1', 'Signal 2'])
    plt.title("Box Plot of Two Analog Signals")
    plt.ylabel("Analog Value")
    plt.grid(True)
    plt.show()
    print(f"Signal 1 mean: {np.mean(data1):.2f}")
    print(f"Signal 2 mean: {np.mean(data2):.2f}")

def show_candlestick_plot(data1, data2, chunk_size, cut_outliers=False, percentile=5):
    df1, avg1 = chunk_to_ohlc_and_avg(data1, chunk_size, cut_outliers, percentile)
    df2, avg2 = chunk_to_ohlc_and_avg(data2, chunk_size, cut_outliers, percentile)

    fig = go.Figure()

    fig.add_trace(go.Candlestick(
        x=list(range(len(df1))),
        open=df1['open'],
        high=df1['high'],
        low=df1['low'],
        close=df1['close'],
        name='Signal 1'
    ))
    fig.add_trace(go.Scatter(
        x=list(range(len(avg1))),
        y=avg1,
        mode='lines+markers',
        name='Avg 1',
        line=dict(color='orange', dash='dot')
    ))

    fig.add_trace(go.Candlestick(
        x=list(range(len(df2))),
        open=df2['open'],
        high=df2['high'],
        low=df2['low'],
        close=df2['close'],
        name='Signal 2',
        increasing_line_color='blue',
        decreasing_line_color='cyan'
    ))
    fig.add_trace(go.Scatter(
        x=list(range(len(avg2))),
        y=avg2,
        mode='lines+markers',
        name='Avg 2',
        line=dict(color='green', dash='dot')
    ))

    fig.update_layout(title="Candlestick Chart with Averages",
                      xaxis_title="Chunk Index",
                      yaxis_title="Analog Value")
    fig.show()

# === CLI ===
if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="ESP32 Analog Signal Plotter")
    parser.add_argument("--port", default="COM10", help="Serial port")
    parser.add_argument("--baud", type=int, default=115200, help="Baud rate")
    parser.add_argument("--duration", type=int, default=60, help="Seconds to read data")
    parser.add_argument("--plot", choices=["box", "candlestick"], default="candlestick", help="Plot type")
    parser.add_argument("--chunk", type=int, default=100, help="Samples per chunk")
    parser.add_argument("--cut_outliers", action='store_true', help="Enable outlier removal")
    parser.add_argument("--percentile", type=int, default=5, help="Percentile cut-off for outliers")

    args = parser.parse_args()

    data1, data2 = collect_data(args.port, args.baud, args.duration)
    if not data1 or not data2:
        print("No data collected.")
    elif args.plot == 'box':
        show_box_plot(data1, data2, args.cut_outliers, args.percentile)
    else:
        show_candlestick_plot(data1, data2, args.chunk, args.cut_outliers, args.percentile)
