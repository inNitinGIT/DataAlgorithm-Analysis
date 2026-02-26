import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
df = pd.read_csv("store.csv")

# Get unique algorithms
algorithms = df["Algorithm"].unique()

plt.figure(figsize=(10,6))

for algo in algorithms:
    algo_data = df[df["Algorithm"] == algo]
    algo_data = algo_data.sort_values("ArraySize")
    plt.plot(
        algo_data["ArraySize"],
        algo_data["Time(ms)"],
        marker='o',
        label=algo
    )

plt.title("Sorting Performance: Time vs Array Size")
plt.xlabel("Array Size (n)")
plt.ylabel("Time (ms)")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.show()