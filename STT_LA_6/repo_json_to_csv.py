import os
import json
import csv
import re
from collections import defaultdict
import codecs

INPUT_FOLDER = "./results_json"
OUTPUT_FILE = "consolidated_vulnerabilities.csv"

TOP_25_CWES = {
    "CWE-787", "CWE-79", "CWE-89", "CWE-416", "CWE-78", "CWE-20", "CWE-125",
    "CWE-22", "CWE-352", "CWE-434", "CWE-476", "CWE-502", "CWE-190", "CWE-287",
    "CWE-798", "CWE-862", "CWE-306", "CWE-119", "CWE-276", "CWE-918",
    "CWE-362", "CWE-94", "CWE-863", "CWE-400", "CWE-770"
}

# Bandit CWE Mapping
BANDIT_CWE_MAP = {
    "B101": "CWE-703", "B102": "CWE-78", "B103": "CWE-676", "B104": "CWE-676",
    "B105": "CWE-327", "B201": "CWE-327", "B301": "CWE-327", "B303": "CWE-327",
    "B304": "CWE-327", "B305": "CWE-327", "B403": "CWE-327", "B404": "CWE-676",
    "B603": "CWE-78", "B604": "CWE-78", "B605": "CWE-78", "B606": "CWE-78",
    "B607": "CWE-78", "B608": "CWE-78", "B609": "CWE-78", "B610": "CWE-78",
}

def extract_cwe(text):
    """Extract CWE IDs from any text or list of tags."""
    if isinstance(text, list):
        text = " ".join(map(str, text))
    matches = re.findall(r"CWE[-_ ]?\d+", str(text).upper())
    return [m.replace("_", "-").replace(" ", "") for m in matches]

def normalize_name(filepath):
    """Extract project and tool names from filename."""
    name = os.path.basename(filepath).replace(".json", "")
    parts = name.split("_")
    if len(parts) >= 2:
        tool = parts[0].capitalize()
        project = parts[1].capitalize()
    else:
        tool, project = "Unknown", "Unknown"
    return project, tool

def parse_file(filepath):
    project, tool = normalize_name(filepath)
    tool_lower = tool.lower()
    findings = []

    # Load JSON 
    try:
        with open(filepath, "r", encoding="utf-8") as f:
            data = json.load(f)
    except UnicodeDecodeError:
        with codecs.open(filepath, "r", encoding="utf-8", errors="ignore") as f:
            data = json.load(f)
    except Exception as e:
        print(f" Error reading {filepath}: {e}")
        return []

    # BANDIT 
    if "bandit" in tool_lower and isinstance(data, dict):
        for result in data.get("results", []):
            test_id = result.get("test_id")
            cwe = BANDIT_CWE_MAP.get(test_id, "CWE-Other")
            findings.append(cwe)

    # SEMGREP 
    elif "semgrep" in tool_lower and isinstance(data, dict):
        for result in data.get("results", []):
            meta = result.get("extra", {}).get("metadata", {})
            cwe_field = meta.get("cwe") or meta.get("cwe_ids") or []
            cwes = extract_cwe(cwe_field) or ["CWE-Other"]
            findings.extend(cwes)


    # CODEQL (SARIF) 
    elif "codeql" in tool_lower and isinstance(data, dict):
        for run in data.get("runs", []):
            rules = run.get("tool", {}).get("driver", {}).get("rules", [])
            for rule in rules:
                tags = rule.get("properties", {}).get("tags", [])
                findings.extend(extract_cwe(tags))

            for result in run.get("results", []):
                text = json.dumps(result)
                findings.extend(extract_cwe(text))

    else:
        print(f"  Skipping {filepath}: unsupported format or structure")
        return []

    # Aggregate findings
    counts = defaultdict(int)
    for cwe in findings:
        counts[cwe] += 1

    rows = []
    for cwe, count in counts.items():
        rows.append({
            "Project_name": project,
            "Tool_name": tool,
            "CWE_ID": cwe,
            "Number_of_Findings": count,
            "Is_In_CWE_Top_25?": "Yes" if cwe in TOP_25_CWES else "No"
        })

    print(f" Processed {os.path.basename(filepath)} ({len(findings)} findings, {len(rows)} CWEs)")
    return rows


def main():
    all_rows = []

    if not os.path.exists(INPUT_FOLDER):
        print(f" Folder '{INPUT_FOLDER}' not found.")
        return

    files = [f for f in os.listdir(INPUT_FOLDER) if f.endswith(".json")]
    if not files:
        print(f"  No JSON files found in {INPUT_FOLDER}")
        return

    for file in files:
        filepath = os.path.join(INPUT_FOLDER, file)
        all_rows.extend(parse_file(filepath))

    if not all_rows:
        print("  No CWE findings detected in any file.")
        return

    with open(OUTPUT_FILE, "w", newline="", encoding="utf-8") as csvfile:
        writer = csv.DictWriter(csvfile, fieldnames=[
            "Project_name", "Tool_name", "CWE_ID",
            "Number_of_Findings", "Is_In_CWE_Top_25?"
        ])
        writer.writeheader()
        writer.writerows(all_rows)

    print(f"\n Consolidated CSV created successfully: {OUTPUT_FILE}")
    print(f"Total records: {len(all_rows)}")

if __name__ == "__main__":
    main()
