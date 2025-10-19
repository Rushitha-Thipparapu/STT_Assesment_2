import pandas as pd
import matplotlib.pyplot as plt

# ---- Configuration ----
CSV_FILE = "consolidated_vulnerabilities.csv"
TOP_25_CWES = {
    "CWE-787", "CWE-79", "CWE-89", "CWE-416", "CWE-78", "CWE-20", "CWE-125",
    "CWE-22", "CWE-352", "CWE-434", "CWE-476", "CWE-502", "CWE-190", "CWE-287",
    "CWE-798", "CWE-862", "CWE-306", "CWE-119", "CWE-276", "CWE-918",
    "CWE-362", "CWE-94", "CWE-863", "CWE-400", "CWE-770"
}
# ------------------------

# Read CSV
df = pd.read_csv(CSV_FILE)

# Clean CWE column
df["CWE_ID"] = df["CWE_ID"].str.strip()

# Group by tool and collect unique CWEs
tool_cwes = df.groupby("Tool_name")["CWE_ID"].apply(set).to_dict()

# Calculate coverage
results = []
for tool, cwes in tool_cwes.items():
    detected_top25 = TOP_25_CWES.intersection(cwes)
    coverage_percent = (len(detected_top25) / len(TOP_25_CWES)) * 100
    results.append({
        "Tool_name": tool,
        "Unique_CWEs_Found": len(cwes),
        "Top25_CWEs_Detected": len(detected_top25),
        "Top25_Coverage(%)": round(coverage_percent, 2)
    })

# Convert to DataFrame
coverage_df = pd.DataFrame(results)
print("\n--- Tool-level CWE Coverage ---")
print(coverage_df)

# Save results
coverage_df.to_csv("tool_level_cwe_coverage.csv", index=False)
print("\n Saved as 'tool_level_cwe_coverage.csv'")

# --- Visualization: Bar Chart ---
plt.figure(figsize=(8,5))
plt.bar(coverage_df["Tool_name"], coverage_df["Top25_Coverage(%)"], color='skyblue')
plt.title("Top 25 CWE Coverage by Tool")
plt.xlabel("Tool Name")
plt.ylabel("Coverage (%)")
plt.ylim(0, 100)
plt.grid(axis="y", linestyle="--", alpha=0.7)
plt.tight_layout()
plt.savefig("cwe_plots.png")
plt.show()
