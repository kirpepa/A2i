import os
import glob
import pandas as pd
import matplotlib.pyplot as plt

def plot_group(data_type):
    """
    data_type = 'random', 'reversed', 'nearly'
    Will draw 6 curves on 1 plot:
    - merge (standard)
    - hybrid th=5,10,20,30,50
    """
    files = []

    merge_file = f"results/merge_{data_type}.csv"
    if os.path.exists(merge_file):
        files.append(merge_file)

    for th in [5,10,20,30,50]:
        f = f"results/hybrid_{data_type}_th{th}.csv"
        if os.path.exists(f):
            files.append(f)

    if not files:
        print(f"No files found for type {data_type}")
        return

    plt.figure(figsize=(10,6))

    for f in files:
        df = pd.read_csv(f)
        base = os.path.basename(f)
        label = base.replace(".csv", "")
        plt.plot(df['n'], df['median_us'], label=label)

    plt.xlabel("n (array size)")
    plt.ylabel("median time (microseconds)")
    plt.title(f"Comparison of algorithms — {data_type}")
    plt.legend()
    plt.grid(True)

    os.makedirs("plots", exist_ok=True)
    out = f"plots/{data_type}.png"
    plt.savefig(out, dpi=150)
    plt.close()
    print("Saved", out)


def main():
    for t in ["random", "reversed", "nearly"]:
        plot_group(t)


if __name__ == "__main__":
    main()
