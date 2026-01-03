import tkinter as tk
from tkinter import ttk, messagebox
import subprocess
import os

class InterpolGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("INTERPOL Global Intelligence System v1.5")
        
        try:
            self.root.state('zoomed') 
        except:
            self.root.geometry("1400x800")
            
        self.root.configure(bg="#1a1a1a")

        self.exe_path = "TermPaperOOPcpp.exe"
        
        self.field_map = [
            ("ID", "ID"), ("First Name", "FIRSTNAME"), ("Middle Name", "MIDDLENAME"),
            ("Last Name", "LASTNAME"), ("Birth Date", "BIRTHDATE"), ("Crime Date", "CRIMEDATE"),
            ("Citizenship", "CITIZENSHIP"), ("Crime Type", "CRIMETYPE"), ("Notice Color", "NOTICECOLOR"),
            ("Alias", "ALIAS"), ("Location", "LOCATION"), ("Height", "HEIGHT"),
            ("Weight", "WEIGHT"), ("Life Status", "STATUS"), ("Arrested", "ISARRESTED")
        ]
        
        self.style_setup()
        self.setup_ui()
        self.load_all_records()

    def style_setup(self):
        style = ttk.Style()
        style.theme_use("clam")
        style.configure("Treeview", background="#2b2b2b", foreground="white", fieldbackground="#2b2b2b", rowheight=32, borderwidth=0)
        style.configure("Treeview.Heading", background="#333", foreground="#3498db", font=('Verdana', 10, 'bold'))
        style.map("Treeview", background=[('selected', '#3498db')])

    def setup_ui(self):
        header = tk.Frame(self.root, bg="#0d0d0d", height=70)
        header.pack(fill="x")
        tk.Label(header, text="INTERPOL CRIMINAL INTELLIGENCE SYSTEM", fg="#3498db", bg="#0d0d0d", font=("Verdana", 20, "bold")).pack(pady=20)

        toolbar = tk.Frame(self.root, bg="#1a1a1a", padx=20, pady=15)
        toolbar.pack(fill="x")

        tk.Button(toolbar, text="+ ADD RECORD", bg="#27ae60", fg="white", font=("Arial", 10, "bold"), width=15, relief="flat", command=self.open_add_window).pack(side=tk.LEFT, padx=5)
        tk.Button(toolbar, text="🔍 SEARCH", bg="#2980b9", fg="white", font=("Arial", 10, "bold"), width=15, relief="flat", command=self.open_search_window).pack(side=tk.LEFT, padx=5)
        tk.Button(toolbar, text="✎ EDIT", bg="#f39c12", fg="white", font=("Arial", 10, "bold"), width=15, relief="flat", command=self.open_edit_window).pack(side=tk.LEFT, padx=5)
        tk.Button(toolbar, text="↔ RANGE", bg="#8e44ad", fg="white", font=("Arial", 10, "bold"), width=15, relief="flat", command=self.open_inrange_window).pack(side=tk.LEFT, padx=5)
        tk.Button(toolbar, text="REFRESH ALL", bg="#c0392b", fg="white", font=("Arial", 10, "bold"), width=15, relief="flat", command=self.load_all_records).pack(side=tk.RIGHT, padx=5)

        table_container = tk.Frame(self.root, bg="#1a1a1a")
        table_container.pack(expand=True, fill="both", padx=20, pady=5)

        cols = [f[0] for f in self.field_map]
        self.tree = ttk.Treeview(table_container, columns=cols, show='headings')
        
        for col in cols:
            self.tree.heading(col, text=col, command=lambda c=col: self.sort_column(c, False))
            self.tree.column(col, width=110, anchor="center")

        v_scroll = ttk.Scrollbar(table_container, orient="vertical", command=self.tree.yview)
        h_scroll = ttk.Scrollbar(self.root, orient="horizontal", command=self.tree.xview)
        self.tree.configure(yscrollcommand=v_scroll.set, xscrollcommand=h_scroll.set)
        
        self.tree.pack(side=tk.LEFT, expand=True, fill="both")
        v_scroll.pack(side=tk.RIGHT, fill="y")
        h_scroll.pack(fill="x", padx=20, pady=(0, 20))

        self.tree.tag_configure('deceased', foreground='#ff4d4d')
        self.tree.tag_configure('alive', foreground='#2ecc71')
        self.tree.tag_configure('unknown', foreground='#f1c40f')

    def sort_column(self, col, reverse):
        l = [(self.tree.set(k, col), k) for k in self.tree.get_children('')]
        try:
            l.sort(key=lambda x: float(x[0]), reverse=reverse)
        except ValueError:
            l.sort(reverse=reverse)
        for index, (val, k) in enumerate(l):
            self.tree.move(k, '', index)
        self.tree.heading(col, command=lambda: self.sort_column(col, not reverse))

    def create_scrollable_window(self, title, color):
        win = tk.Toplevel(self.root)
        win.title(title)

        win.geometry("500x850+5+5") 
        win.configure(bg="#1a1a1a")
        
        canvas = tk.Canvas(win, bg="#1a1a1a", highlightthickness=0)
        scrollbar = ttk.Scrollbar(win, orient="vertical", command=canvas.yview)
        scrollable_frame = tk.Frame(canvas, bg="#1a1a1a")

        scrollable_frame.bind("<Configure>", lambda e: canvas.configure(scrollregion=canvas.bbox("all")))
        canvas.create_window((0, 0), window=scrollable_frame, anchor="nw")
        canvas.configure(yscrollcommand=scrollbar.set)

        canvas.pack(side="left", fill="both", expand=True, padx=10)
        scrollbar.pack(side="right", fill="y")
        
        tk.Label(scrollable_frame, text=title.upper(), fg=color, bg="#1a1a1a", font=("Arial", 11, "bold")).pack(pady=10)
        return win, scrollable_frame

    def open_search_window(self):
        win, frame = self.create_scrollable_window("Search Criteria", "#3498db")
        entries = {}
        for label, tag in self.field_map:
            tk.Label(frame, text=label, bg="#1a1a1a", fg="#888", font=("Arial", 8)).pack(anchor="w", pady=(2, 0))
            e = tk.Entry(frame, width=50, bg="#2b2b2b", fg="white", borderwidth=0)
            e.pack(pady=(0, 5), ipady=2); entries[tag] = e
            
        def execute():
            cmd = "SEARCH"
            active = False
            for tag, entry in entries.items():
                val = entry.get().strip()
                if val:
                    cmd += f" {tag} {val}"
                    active = True
            if active: self.update_table(self.call_backend(cmd))
            win.destroy()
        tk.Button(frame, text="RUN SEARCH", bg="#2980b9", fg="white", font=("Arial", 10, "bold"), width=35, command=execute).pack(pady=15)

    def open_add_window(self):
        win, frame = self.create_scrollable_window("New Criminal Data", "#27ae60")
        entries = {}
        for label, tag in self.field_map:
            tk.Label(frame, text=label, bg="#1a1a1a", fg="#888", font=("Arial", 8)).pack(anchor="w", pady=(2, 0))
            e = tk.Entry(frame, width=50, bg="#333", fg="white", bd=0)
            e.pack(pady=(0, 5), ipady=2); entries[tag] = e
            
        def save():
            data = ";".join([entries[tag].get() for _, tag in self.field_map])
            self.call_backend(f"ADD {data}"); win.destroy(); self.load_all_records()
        tk.Button(frame, text="COMMIT DATA", bg="#27ae60", fg="white", font=("Arial", 10, "bold"), width=35, command=save).pack(pady=15)

    def call_backend(self, command):
        try:
            with open("input.txt", "w", encoding="utf-8") as f: f.write(command)
            subprocess.run([self.exe_path], creationflags=subprocess.CREATE_NO_WINDOW)
            if os.path.exists("output.txt"):
                with open("output.txt", "r", encoding="utf-8") as f: return f.readlines()
            return []
        except Exception as e:
            messagebox.showerror("System Error", str(e)); return []

    def update_table(self, lines):
        for item in self.tree.get_children(): self.tree.delete(item)
        for line in lines:
            line = line.strip()
            if not line or "NOT_FOUND" in line: continue
            parts = line.split('|')
            if len(parts) >= 15:
                status = str(parts[13]).strip()
                tag = 'alive'
                if status == "0" or "Deceased" in status: tag = 'deceased'
                elif status == "2" or "Unknown" in status: tag = 'unknown'
                self.tree.insert("", tk.END, values=tuple(parts), tags=(tag,))

    def load_all_records(self):
        self.update_table(self.call_backend("GET_ALL"))

    def open_edit_window(self):
        selected = self.tree.selection()
        if not selected: messagebox.showwarning("Warning", "Select a record!"); return
        item = self.tree.item(selected[0])['values']
        win = tk.Toplevel(self.root); win.title(f"Edit ID: {item[0]}"); win.configure(bg="#1a1a1a")
        edits = {}; fields = [("LOCATION", 10), ("NOTICECOLOR", 8), ("STATUS", 13), ("ISARRESTED", 14)]
        for tag, idx in fields:
            tk.Label(win, text=f"NEW {tag}:", bg="#1a1a1a", fg="white").pack(pady=5)
            e = tk.Entry(win, width=35); e.insert(0, item[idx]); e.pack(padx=40); edits[tag] = e
        def apply():
            for t, entry in edits.items(): self.call_backend(f"UPDATE {item[0]} {t} {entry.get()}")
            win.destroy(); self.load_all_records()
        tk.Button(win, text="UPDATE", bg="#f39c12", fg="white", width=25, command=apply).pack(pady=20)

    def open_inrange_window(self):
        win = tk.Toplevel(self.root); win.title("Range Search"); win.geometry("350x300"); win.configure(bg="#1a1a1a")
        tk.Label(win, text="Field (HEIGHT, WEIGHT, ID):", bg="#1a1a1a", fg="white").pack(pady=10)
        f_e = tk.Entry(win, width=30); f_e.pack()
        tk.Label(win, text="Min:", bg="#1a1a1a", fg="white").pack(); min_e = tk.Entry(win, width=30); min_e.pack()
        tk.Label(win, text="Max:", bg="#1a1a1a", fg="white").pack(); max_e = tk.Entry(win, width=30); max_e.pack()
        def run():
            self.update_table(self.call_backend(f"INRANGE {f_e.get().upper()} {min_e.get()} {max_e.get()}"))
            win.destroy()
        tk.Button(win, text="APPLY", bg="#8e44ad", fg="white", width=20, command=run).pack(pady=20)

if __name__ == "__main__":
    root = tk.Tk(); app = InterpolGUI(root); root.mainloop()