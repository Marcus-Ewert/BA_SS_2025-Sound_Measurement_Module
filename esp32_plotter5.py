import serial
import pandas as pd
import matplotlib.pyplot as plt
import plotly.graph_objects as go
import plotly.io as pio
import argparse
import time
import numpy as np

pio.renderers.default = 'browser'

# === Data Acquisition ===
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

# === Outlier Filtering ===
# Filters percentile from low and high values over the passed array
def remove_outliers(data, percentile):
    low = np.percentile(data, percentile)
    high = np.percentile(data, 100 - percentile)
    return [x for x in data if low <= x <= high]

# === Chunking and Averaging ===
def chunk_data(data, chunk_size, cut_outliers=False, percentile=5):
    chunks = []
    for i in range(0, len(data), chunk_size):
        chunk = data[i:i + chunk_size]
        if len(chunk) < chunk_size:
            continue                    # if not enough datapoints for a chunk are left, then skip
        if cut_outliers:
            chunk = remove_outliers(chunk, percentile)
        if chunk:
            chunks.append(chunk)
    return chunks

def compute_chunk_averages(chunks):

    return [np.mean(c) for c in chunks]

# === Matplotlib Box Plot ===
def show_box_plot_by_chunk(chu1, chu2):
    labels = [f'C{i+1}' for i in range(len(chu1))]

    fig, axs = plt.subplots(2, 1, figsize=(10, 6), sharex=True)

    axs[0].boxplot(chu1, labels=labels)
    axs[0].set_title(f'Signal 1 - Box Plot - {args.chunk} Samples per Chunk')
    axs[0].set_ylabel('ADC Value')

    axs[1].boxplot(chu2, labels=labels)
    axs[1].set_title(f'Signal 2 - Box Plot - {args.chunk} Samples per Chunk')
    axs[1].set_ylabel('ADC Value')
    axs[1].set_xlabel('Chunk')

    plt.tight_layout()
    plt.show()

# === Plotly Line Plot (Chunk Averages) ===
def show_chunk_avg_plot(avg1, avg2):
    fig = go.Figure()

    fig.add_trace(go.Scatter(
        x=list(range(len(avg1))),
        y=avg1,
        mode='lines+markers',
        name='Signal 1 Avg',
        line=dict(color='orange')
    ))

    fig.add_trace(go.Scatter(
        x=list(range(len(avg2))),
        y=avg2,
        mode='lines+markers',
        name='Signal 2 Avg',
        line=dict(color='blue')
    ))

    fig.update_layout(title="Chunk Average Values",
                      xaxis_title="Chunk Index",
                      yaxis_title="Average Analog Value",
                      hovermode='x unified')
    fig.show()

# === Main CLI ===
if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="ESP32 Analog Signal Plotter")
    parser.add_argument("--port", default="COM10", help="Serial port")
    parser.add_argument("--baud", type=int, default=115200, help="Baud rate")
    parser.add_argument("--duration", type=int, default=3, help="Seconds to read data")
    parser.add_argument("--chunk", type=int, default=500, help="Samples per chunk")
    parser.add_argument("--cut_outliers", action='store_true', help="Enable outlier removal")
    parser.add_argument("--percentile", type=int, default=5, help="Percentile cut-off for outliers")

    args = parser.parse_args()

    data1, data2 = collect_data(args.port, args.baud, args.duration)
    if not data1 or not data2:
        print("No data collected.")
        exit(1)

    data1_filtered = remove_outliers(data1, args.percentile)
    data2_filtered = remove_outliers(data2, args.percentile)

    chunks1 = chunk_data(data1, args.chunk, args.cut_outliers, args.percentile)
    chunks2 = chunk_data(data2, args.chunk, args.cut_outliers, args.percentile)

    avg1 = compute_chunk_averages(chunks1)
    avg2 = compute_chunk_averages(chunks2)


    print(f"Signal 1 - entire dataset, mean:\t\t{np.mean(data1):.2f},\tStd Dev: {np.std(data1):.2f}")
    print(f"Signal 1 - entire dataset filtered, mean:\t{np.mean(data1_filtered):.2f},\tStd Dev: {np.std(data1_filtered):.2f}")
    #print(f"Signal 1 - Mean of chunk averages: {np.mean(avg1):.2f}, Std Dev: {np.std(data1):.2f}")
    print("\n")
    print(f"Signal 2 - entire dataset, mean:\t\t{np.mean(data2):.2f},\tStd Dev: {np.std(data2):.2f}")
    print(f"Signal 2 - entire dataset filtered, mean:\t{np.mean(data2_filtered):.2f},\tStd Dev: {np.std(data2_filtered):.2f}")
    #print(f"Signal 2 - Mean of chunk averages: {np.mean(avg2):.2f}, Std Dev: {np.std(data2):.2f}")

    show_box_plot_by_chunk(chunks1, chunks2)

    #show_chunk_avg_plot(avg1, avg2)
