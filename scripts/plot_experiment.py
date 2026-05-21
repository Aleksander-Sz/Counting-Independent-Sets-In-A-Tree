#!/usr/bin/env python3
"""
Plot avg_solver_time_ns vs tree size from an experiment results .txt file.

Usage:
  python3 scripts/plot_experiment.py experiments/sizes_10_20_count_5.txt
  python3 scripts/plot_experiment.py path/to/results.txt -o custom_plot.png
"""

from __future__ import annotations

import argparse
import csv
from pathlib import Path


def load_experiment_data(path: Path) -> tuple[list[int], list[float], list[str]]:
    """Parse experiment file: comment lines (#), then CSV with header size,..."""
    comment_lines: list[str] = []
    data_rows: list[tuple[int, float]] = []
    in_csv = False

    with path.open(encoding="utf-8") as f:
        for raw in f:
            line = raw.strip()
            if not line:
                continue
            if line.startswith("#"):
                comment_lines.append(line)
                continue
            if line.startswith("size,"):
                in_csv = True
                continue
            if in_csv:
                row = next(csv.reader([line]))
                if len(row) < 3:
                    continue
                data_rows.append((int(row[0]), float(row[2])))

    if not data_rows:
        raise ValueError(f"No data rows found in {path}")

    sizes = [r[0] for r in data_rows]
    times_ns = [r[1] for r in data_rows]
    return sizes, times_ns, comment_lines


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Plot avg_solver_time_ns vs size from an experiment .txt file."
    )
    parser.add_argument(
        "experiment_file",
        type=Path,
        help="Path to experiment results (e.g. experiments/sizes_10_20_count_5.txt)",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        default=None,
        help="Output image path (default: <input_stem>_plot.png next to input file)",
    )
    args = parser.parse_args()

    exp_path = args.experiment_file.resolve()
    if not exp_path.is_file():
        raise SystemExit(f"File not found: {exp_path}")

    sizes, times_ns, _comments = load_experiment_data(exp_path)

    try:
        import matplotlib.pyplot as plt
    except ImportError as e:
        raise SystemExit(
            "matplotlib is required. Install with: pip install matplotlib"
        ) from e

    out_path = args.output
    if out_path is None:
        out_path = exp_path.with_name(exp_path.stem + "_plot.png")
    else:
        out_path = out_path.resolve()

    fig, ax = plt.subplots(figsize=(8, 5))
    ax.plot(sizes, times_ns, marker="o", linewidth=1.5, markersize=6)
    ax.set_xlabel("Liczba wierzchołków")
    ax.set_ylabel("Średni czas działania solvera (ns)")
    ax.set_title("Zliczacz zbiorów niezależnych: czas vs rozmiar drzewa")
    ax.grid(True, alpha=0.3)
    if len(sizes) >= 2 and sizes[0] > 0 and sizes[-1] / sizes[0] >= 10:
        ax.set_xscale("log")
        ax.set_yscale("log")

    fig.tight_layout()
    out_path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out_path, dpi=150)
    plt.close(fig)
    print(f"Saved plot to {out_path}")


if __name__ == "__main__":
    main()
