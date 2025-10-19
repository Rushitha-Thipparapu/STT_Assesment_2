# reaching_definitions_all.py

import csv
import os
from collections import defaultdict

class Block:
    def __init__(self, id, statements):
        self.id = id
        self.statements = statements
        self.next_blocks = []
        self.predecessors = []
        self.gen = set()
        self.kill = set()
        self.in_set = set()
        self.out_set = set()

def parse_code(file_path):
    lines = []
    with open(file_path, 'r') as f:
        for idx, line in enumerate(f, start=1):
            code_line = line.strip()
            if code_line and not code_line.startswith('//'):
                lines.append((idx, code_line))
    return lines

def create_blocks(lines):
    leaders = {0}
    for i, (_ln, stmt) in enumerate(lines):
        s = stmt.lower()
        if any(s.startswith(k) for k in ['if (', 'for (', 'while (']): 
            leaders.add(i)
            if i+1 < len(lines):
                leaders.add(i+1)
        if s.startswith('} else'):
            leaders.add(i)
            if i+1 < len(lines):
                leaders.add(i+1)
        if '}' in s or any(k in s for k in ['return', 'break', 'continue']):
            if i+1 < len(lines):
                leaders.add(i+1)
    leaders = sorted(leaders)
    blocks = []
    for idx, start in enumerate(leaders):
        end = leaders[idx+1] if idx+1 < len(leaders) else len(lines)
        blocks.append(Block(idx, lines[start:end]))
    return blocks

def link_blocks(blocks):
    for i, block in enumerate(blocks):
        if i+1 < len(blocks):
            block.next_blocks.append(blocks[i+1])
        last_stmt = block.statements[-1][1].lower()
        if 'if (' in last_stmt:
            if i+1 < len(blocks):
                block.next_blocks.append(blocks[i+1])
            for j in range(i+1, len(blocks)):
                if blocks[j].statements[0][1].lower().startswith('} else'):
                    if j+1 < len(blocks):
                        block.next_blocks.append(blocks[j+1])
                    break
        elif any(last_stmt.startswith(k) for k in ['for (', 'while (']): 
            if i+1 < len(blocks):
                blocks[i+1].next_blocks.append(block)
    for b in blocks:
        b.predecessors = []
    for b in blocks:
        for nb in b.next_blocks:
            nb.predecessors.append(b)

def identify_definitions(blocks):
    defs = {}
    id_counter = 1
    for b in blocks:
        for ln, stmt in b.statements:
            stmt = stmt.strip()
            if '=' in stmt and not stmt.startswith(('if', 'for', 'while')):
                var = stmt.split('=')[0].strip()
                defs[f"D{id_counter}"] = (ln, var)
                id_counter += 1
    return defs

def compute_gen_kill(blocks, defs):
    var_to_defs = defaultdict(set)
    for d, (_, var) in defs.items():
        var_to_defs[var].add(d)
    for b in blocks:
        b_vars = set()
        for ln, stmt in b.statements:
            stmt = stmt.strip()
            if '=' in stmt and not stmt.startswith(('if', 'for', 'while')):
                var = stmt.split('=')[0].strip()
                for d, (_, dv) in defs.items():
                    if dv == var and ln == defs[d][0]:
                        b.gen.add(d)
                        b_vars.add(var)
        for var in b_vars:
            b.kill.update(var_to_defs[var] - b.gen)

def reaching_definitions(blocks):
    for b in blocks:
        b.in_set = set()
        b.out_set = b.gen.copy()
    changed = True
    iteration = 0
    iterations = []
    while changed:
        iteration += 1
        changed = False
        snapshot = []
        for b in blocks:
            in_new = set()
            for p in b.predecessors:
                in_new.update(p.out_set)
            out_new = b.gen.union(in_new - b.kill)
            if in_new != b.in_set or out_new != b.out_set:
                changed = True
            b.in_set = in_new
            b.out_set = out_new
            snapshot.append({
                "block": b.id,
                "gen": sorted(b.gen),
                "kill": sorted(b.kill),
                "in": sorted(b.in_set),
                "out": sorted(b.out_set)
            })
        iterations.append((iteration, snapshot))
    return iterations

def save_definitions_csv(defs, filename):
    with open(filename, 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(['Definition_ID', 'Line_Number', 'Variable'])
        for d, (ln, var) in defs.items():
            writer.writerow([d, ln, var])

def save_iterations_csv(iterations, filename):
    with open(filename, 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(['Iteration', 'Block', 'gen[B]', 'kill[B]', 'in[B]', 'out[B]'])
        for iter_num, snapshot in iterations:
            for row in snapshot:
                writer.writerow([
                    iter_num,
                    f"B{row['block']}",
                    ','.join(row['gen']),
                    ','.join(row['kill']),
                    ','.join(row['in']),
                    ','.join(row['out'])
                ])

if __name__ == "__main__":
    folder = "codes"  # folder containing all .c files
    for file_name in os.listdir(folder):
        if file_name.endswith(".c"):
            code_file = os.path.join(folder, file_name)
            program_name = file_name.replace(".c", "")
            print(f"Processing {program_name} ...")
            lines = parse_code(code_file)
            blocks = create_blocks(lines)
            link_blocks(blocks)
            defs = identify_definitions(blocks)
            compute_gen_kill(blocks, defs)
            iterations = reaching_definitions(blocks)

            save_definitions_csv(defs, f"{program_name}_definitions_map.csv")
            save_iterations_csv(iterations, f"{program_name}_rd_iterations.csv")
            print(f"CSV files generated for {program_name}")
