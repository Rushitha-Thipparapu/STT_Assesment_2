# cfg_matrix_dot.py
from graphviz import Digraph

class Block:
    def __init__(self, id, statements):
        self.id = id
        self.statements = statements
        self.next_blocks = []

class MatrixCFG:
    def __init__(self, file_path):
        self.file_path = file_path
        self.blocks = []

    def read_code(self):
        lines = []
        with open(self.file_path, 'r') as f:
            for idx, line in enumerate(f, start=1):
                code_line = line.strip()
                if code_line and not code_line.startswith('//'):
                    lines.append((idx, code_line))
        return lines

    def find_leaders(self, lines):
        leaders = {0}  # first statement always a leader
        for i, (_ln, stmt) in enumerate(lines):
            s = stmt.lower()
            if any(s.startswith(k) for k in ['if (', 'for (', 'while (']):
                leaders.add(i)
                if i + 1 < len(lines):
                    leaders.add(i + 1)
            if s.startswith('} else'):
                leaders.add(i)
                if i + 1 < len(lines):
                    leaders.add(i + 1)
            if '}' in s or any(k in s for k in ['return', 'break', 'continue']):
                if i + 1 < len(lines):
                    leaders.add(i + 1)
        return sorted(leaders)

    def create_blocks(self, lines):
        leaders = self.find_leaders(lines)
        for idx, start in enumerate(leaders):
            end = leaders[idx + 1] if idx + 1 < len(leaders) else len(lines)
            self.blocks.append(Block(idx, lines[start:end]))

    def link_blocks(self):
        for i, block in enumerate(self.blocks):
            if i + 1 < len(self.blocks):
                block.next_blocks.append(self.blocks[i + 1])
            last_stmt = block.statements[-1][1].lower()
            # Simple branch connection
            if 'if (' in last_stmt:
                # true branch → next block
                if i + 1 < len(self.blocks):
                    block.next_blocks.append(self.blocks[i + 1])
                # false branch → next after else
                for j in range(i+1, len(self.blocks)):
                    if self.blocks[j].statements[0][1].lower().startswith('} else'):
                        if j + 1 < len(self.blocks):
                            block.next_blocks.append(self.blocks[j + 1])
                        break
            elif any(last_stmt.startswith(k) for k in ['for (', 'while (']):
                # loop back edge
                if i + 1 < len(self.blocks):
                    self.blocks[i + 1].next_blocks.append(block)

    def export_dot(self, output="Library_cfg"):
        dot = Digraph(comment="CFG - Library Management System")
        dot.attr(rankdir='TB')
        for block in self.blocks:
            label = f"B{block.id}:\\n" + "\\n".join([s for (_ln, s) in block.statements])
            dot.node(f"B{block.id}", label, shape='box')
        for block in self.blocks:
            for nb in block.next_blocks:
                dot.edge(f"B{block.id}", f"B{nb.id}")
        dot.render(output, format='png', cleanup=False)
        print(f" CFG DOT and PNG generated as {output}.dot and {output}.png")

if __name__ == "__main__":
    cfg = MatrixCFG("codes/code_3.c")
    code_lines = cfg.read_code()
    cfg.create_blocks(code_lines)
    cfg.link_blocks()
    cfg.export_dot()