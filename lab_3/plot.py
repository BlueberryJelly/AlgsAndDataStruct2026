import json
import math
from collections.abc import Callable
from dataclasses import dataclass
from operator import attrgetter
from pathlib import Path

import matplotlib.pyplot as plt
from matplotlib.axes import Axes

SAMPLES_DIR: Path = Path(__file__).parent / "samples"
FIGURES_DIR: Path = Path(__file__).parent / "plots"

SCENARIOS: dict[str, str] = {
    "a.jsonl": "а) случайные (среднее по 100)",
    "b.jsonl": "б) отсортированный",
    "c.jsonl": "в) обратно отсортированный",
}


@dataclass(frozen=True, slots=True)
class Sample:
    size: int
    comparisons: int
    copies: int


@dataclass(frozen=True, slots=True)
class Complexity:
    label: str
    func: Callable[[float], float]


type Runs = dict[str, list[Sample]]

LINEAR = Complexity("O(n)", lambda n: n)
QUADRATIC = Complexity("O(n²)", lambda n: n * n)
LINEARITHMIC = Complexity("O(n log n)", lambda n: n * math.log2(n))

THEORY: dict[str, dict[str, Complexity]] = {
    "a.jsonl": {
        "bubble sort": QUADRATIC,
        "comb sort": LINEARITHMIC,
        "heap sort": LINEARITHMIC,
    },
    "b.jsonl": {
        "bubble sort": LINEAR,
        "comb sort": LINEARITHMIC,
        "heap sort": LINEARITHMIC,
    },
    "c.jsonl": {
        "bubble sort": QUADRATIC,
        "comb sort": QUADRATIC,
        "heap sort": LINEARITHMIC,
    },
}

METRICS: dict[str, str] = {
    "Число сравнений": "comparisons",
    "Число копирований": "copies",
}


def parse_sample(case: dict) -> Sample:
    stats: dict = case["stats"][0]
    return Sample(
        size=case["case_size"],
        comparisons=stats["comparison_count"],
        copies=stats["copy_count"],
    )


def load_runs(path: Path) -> Runs:
    runs: Runs = {}

    for line in path.read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue

        record: dict = json.loads(line)
        runs[record["sort_name"]] = [parse_sample(case) for case in record["sizes"]]

    return runs


def fit_reference(
    sizes: list[int], complexity: Complexity
) -> list[float]:
    return [complexity.func(size) for size in sizes]


def plot_metric(
    ax: Axes,
    runs: Runs,
    theory: dict[str, Complexity],
    metric: str,
    ylabel: str,
) -> None:
    getter = attrgetter(metric)
    for sort_name, samples in runs.items():
        sizes = [sample.size for sample in samples]
        values = [getter(sample) for sample in samples]

        (line,) = ax.plot(sizes, values, marker="o", label=sort_name)

        complexity = theory.get(sort_name)
        if complexity is None:
            continue

        if sort_name == "bubble sort" and metric == "copies":
            reference = fit_reference(sizes, LINEAR)
            reference_label = LINEAR.label
        else:
            reference = fit_reference(sizes, complexity)
            reference_label = complexity.label
        if any(reference):
            ax.plot(
                sizes,
                reference,
                linestyle="--",
                color=line.get_color(),
                label=f"{sort_name}: теория {reference_label}",
            )

    ax.set_title(ylabel)
    ax.set_xlabel("Длина массива")
    ax.set_ylabel(ylabel)
    ax.set_yscale("log")
    ax.grid(True)
    ax.legend(loc="upper left", fontsize="small")


def plot_scenario(file_name: str, scenario: str) -> None:
    runs = load_runs(SAMPLES_DIR / file_name)

    fig, axes = plt.subplots(1, len(METRICS), figsize=(14, 5))
    fig.suptitle(scenario)

    for ax, (label, metric) in zip(axes, METRICS.items(), strict=True):
        plot_metric(ax, runs, THEORY[file_name], metric, label)

    fig.tight_layout()
    fig.savefig(FIGURES_DIR / f"{Path(file_name).stem}.png", dpi=150)


def main() -> None:
    FIGURES_DIR.mkdir(exist_ok=True)

    for file_name, scenario in SCENARIOS.items():
        plot_scenario(file_name, scenario)

    plt.show()


if __name__ == "__main__":
    main()
