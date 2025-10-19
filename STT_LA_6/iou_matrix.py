import pandas as pd
import itertools
import seaborn as sns
import matplotlib.pyplot as plt

# ---------- Load Data ----------
data = pd.read_csv("consolidated_vulnerabilities.csv")

# Ensure consistent naming and stripping
data["Tool_name"] = data["Tool_name"].str.strip().str.capitalize()
data["CWE_ID"] = data["CWE_ID"].astype(str).str.strip()

# ---------- Extract Unique CWEs per Tool ----------
tool_cwes = (
    data.groupby("Tool_name")["CWE_ID"]
    .apply(set)
    .to_dict()
)

tools = list(tool_cwes.keys())
iou_matrix = pd.DataFrame(0.0, index=tools, columns=tools)

# ---------- Compute Pairwise IoU (Jaccard Index) ----------
for t1, t2 in itertools.combinations_with_replacement(tools, 2):
    cwes_t1 = tool_cwes[t1]
    cwes_t2 = tool_cwes[t2]

    intersection = len(cwes_t1.intersection(cwes_t2))
    union = len(cwes_t1.union(cwes_t2))
    iou = intersection / union if union != 0 else 0.0

    iou_matrix.loc[t1, t2] = iou
    iou_matrix.loc[t2, t1] = iou  # symmetric

# ---------- Display + Save ----------
print("\n--- Tool × Tool IoU (Jaccard Index) Matrix ---")
print(iou_matrix.round(2))

iou_matrix.to_csv("tool_iou_matrix.csv", index=True)
print("\n Saved as 'tool_iou_matrix.csv'")

# ---------- Create Heatmap ----------
plt.figure(figsize=(8, 6))
sns.heatmap(
    iou_matrix,
    annot=True,
    fmt=".2f",
    cmap="Blues",
    linewidths=0.5,
    cbar_kws={'label': 'IoU (Jaccard Index)'},
)
plt.title("Tool × Tool CWE Overlap (IoU Heatmap)", fontsize=14, weight='bold')
plt.xlabel("Tools")
plt.ylabel("Tools")
plt.tight_layout()

# Save and show
plt.savefig("tool_iou_heatmap.png", dpi=300)
plt.show()
print(" Heatmap saved as 'tool_iou_heatmap.png'")
