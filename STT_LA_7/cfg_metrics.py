# cyclomatic_metrics.py
from graphviz import Digraph

def compute_metrics(dot_file):
    nodes = set()
    edges = set()

    with open(dot_file, 'r') as f:
        for line in f:
            line = line.strip()
            if '->' in line:
                parts = line.split('->')
                src = parts[0].strip()
                dst = parts[1].split('[')[0].strip()
                nodes.add(src)
                nodes.add(dst)
                edges.add((src, dst))
            elif '[' in line and 'label' in line:
                node_name = line.split('[')[0].strip()
                nodes.add(node_name)

    N = len(nodes)
    E = len(edges)
    CC = E - N + 2
    return N, E, CC

if __name__ == "__main__":
    programs = {
        "Bank": "Bank_cfg.dot",
        "Treasure": "Treasure_cfg.dot",
        "Library": "Library_cfg.dot"
    }

    print("{:<10} {:<15} {:<15} {:<20}".format("Program", "No. of Nodes", "No. of Edges", "Cyclomatic Complexity"))
    for name, file in programs.items():
        N, E, CC = compute_metrics(file)
        print("{:<10} {:<15} {:<15} {:<20}".format(name, N, E, CC))
