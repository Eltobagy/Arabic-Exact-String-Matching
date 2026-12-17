
import pandas as pd
import matplotlib.pyplot as plt

# Read benchmark results
df = pd.read_csv("results/benchmark_results.csv")

# Plot 1: Execution time
for language in ["Arabic", "English"]:
    for representation in ["Bytes", "Unicode"]:
        subset = df[
            (df["Language"] == language) &
            (df["Representation"] == representation)
        ]

        plt.figure(figsize=(9, 5))

        plt.bar(
            subset["Algorithm"],
            subset["Median_us"]
        )

        plt.title(
            f"{language} - {representation}: Execution Time"
        )
        plt.xlabel("Algorithm")
        plt.ylabel("Median Execution Time (microseconds)")
        plt.tight_layout()

        filename = (
            f"plots/{language.lower()}_{representation.lower()}_time.png"
        )

        plt.savefig(filename, dpi=300)
        plt.close()

# Plot 2: Number of comparisons
comparison_df = df[
    df["Algorithm"].isin(["Naive", "KMP", "BMH"])
]

for language in ["Arabic", "English"]:
    for representation in ["Bytes", "Unicode"]:
        subset = comparison_df[
            (comparison_df["Language"] == language) &
            (comparison_df["Representation"] == representation)
        ]

        plt.figure(figsize=(9, 5))

        plt.bar(
            subset["Algorithm"],
            subset["Comparisons"]
        )

        plt.title(
            f"{language} - {representation}: Character Comparisons"
        )
        plt.xlabel("Algorithm")
        plt.ylabel("Number of Comparisons")
        plt.tight_layout()

        filename = (
            f"plots/{language.lower()}_{representation.lower()}_comparisons.png"
        )

        plt.savefig(filename, dpi=300)
        plt.close()

print("All plots generated successfully!")
