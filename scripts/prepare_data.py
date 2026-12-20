import argparse
import bz2
import hashlib
import json
import random
import re
import shutil
import ssl
import sys
import urllib.error
import urllib.request
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path


DATASET_URL = (
    "https://media.githubusercontent.com/media/facebookresearch/CRAG/"
    "main/data/crag_task_1_and_2_dev_v4.jsonl.bz2"
)
DATASET_FILE_NAME = "crag_task_1_and_2_dev_v4.jsonl.bz2"
DATASET_SHA256 = "afa29f2b3facfb5d15aa9cded00d5ec90ff76f3e67279e7b99cfe86659a641ca"

DOMAINS = ["finance", "music", "movie", "sports", "open"]
TYPES = [
    "simple",
    "simple_w_condition",
    "comparison",
    "aggregation",
    "set",
    "multi-hop",
    "post-processing",
    "false_premise",
]
DYNAMISMS = ["static", "slow-changing", "fast-changing", "real-time"]
AXES = {"domain": DOMAINS, "type": TYPES, "dynamism": DYNAMISMS}

FORMATS = ["txt", "csv", "json"]
NEW_LINE_BYTE = 10
WORD_PATTERN = re.compile(r"[0-9a-z\u0080-\U0010ffff]+")
WHITESPACE_PATTERN = re.compile(r"\s+")


@dataclass
class Example:
    id: str
    domain: int
    type: int
    dynamism: int
    question: str

    @property
    def profile(self) -> tuple[int, int, int]:
        return self.domain, self.type, self.dynamism


def parse_arguments() -> argparse.Namespace:
    root = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(
        description="Download CRAG and prepare a stratified train/test split."
    )
    parser.add_argument("--data-dir", type=Path, default=root / "data")
    parser.add_argument("--test-size", type=float, default=0.2)
    parser.add_argument("--similarity", type=float, default=0.7)
    parser.add_argument("--seed", type=int, default=47)
    parser.add_argument("--format", choices=FORMATS, default="txt")
    arguments = parser.parse_args()

    if not 0 < arguments.test_size < 1:
        parser.error("--test-size must be between 0 and 1")
    if not 0 < arguments.similarity <= 1:
        parser.error("--similarity must be in (0, 1]")

    return arguments


def compute_sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as file:
        for chunk in iter(lambda: file.read(1 << 20), b""):
            digest.update(chunk)

    return digest.hexdigest()


def create_ssl_context() -> ssl.SSLContext:
    try:
        import certifi
    except ImportError:
        return ssl.create_default_context()

    return ssl.create_default_context(cafile=certifi.where())


def download(raw_dir: Path) -> Path:
    raw_dir.mkdir(parents=True, exist_ok=True)
    target = raw_dir / DATASET_FILE_NAME
    if target.exists() and compute_sha256(target) == DATASET_SHA256:
        print(f"Using cached {target}")
        return target

    partial = target.with_name(target.name + ".part")
    print(f"Downloading {DATASET_URL}")
    try:
        response = urllib.request.urlopen(DATASET_URL, context=create_ssl_context())
    except urllib.error.URLError as error:
        if isinstance(error.reason, ssl.SSLCertVerificationError):
            raise RuntimeError(
                "Python cannot verify HTTPS certificates. "
                "Run: pip install -r scripts/requirements.txt"
            ) from error
        raise

    with response, partial.open("wb") as file:
        total = int(response.headers.get("Content-Length", 0))
        downloaded = 0
        while chunk := response.read(1 << 20):
            file.write(chunk)
            downloaded += len(chunk)
            if total:
                print(
                    f"\r  {downloaded / 1e6:.0f} / {total / 1e6:.0f} MB",
                    end="",
                    flush=True,
                )
    print()

    if compute_sha256(partial) != DATASET_SHA256:
        partial.unlink()
        raise RuntimeError("Downloaded file does not match the expected checksum")

    shutil.move(partial, target)
    return target


def normalize_text(text: str) -> str:
    return WHITESPACE_PATTERN.sub(" ", text).strip()


def label_index(axis: str, value: str, interaction_id: str) -> int:
    try:
        return AXES[axis].index(value)
    except ValueError:
        raise ValueError(
            f"Unknown {axis} label '{value}' in example {interaction_id}"
        ) from None


def load_examples(path: Path) -> list[Example]:
    examples = []
    seen_ids = set()
    with bz2.open(path, "rt", encoding="utf-8") as file:
        for line in file:
            record = json.loads(line)
            interaction_id = record["interaction_id"]
            if interaction_id in seen_ids:
                raise ValueError(f"Duplicate interaction id {interaction_id}")
            seen_ids.add(interaction_id)

            examples.append(
                Example(
                    id=interaction_id,
                    domain=label_index("domain", record["domain"], interaction_id),
                    type=label_index("type", record["question_type"], interaction_id),
                    dynamism=label_index(
                        "dynamism", record["static_or_dynamic"], interaction_id
                    ),
                    question=normalize_text(record["query"]),
                )
            )
            print(f"\r  Parsed {len(examples)} questions", end="", flush=True)
    print()

    return examples


def find_root(parents: list[int], index: int) -> int:
    while parents[index] != index:
        parents[index] = parents[parents[index]]
        index = parents[index]

    return index


def group_near_duplicates(examples: list[Example], similarity: float) -> list[list[int]]:
    word_sets = [set(WORD_PATTERN.findall(example.question.lower())) for example in examples]
    parents = list(range(len(examples)))

    for i in range(len(examples)):
        for j in range(i + 1, len(examples)):
            left = word_sets[i]
            right = word_sets[j]
            union = len(left | right)
            if union and len(left & right) / union >= similarity:
                parents[find_root(parents, i)] = find_root(parents, j)

    groups = defaultdict(list)
    for index in range(len(examples)):
        groups[find_root(parents, index)].append(index)

    return sorted(groups.values(), key=lambda group: group[0])


def split_groups(
    examples: list[Example],
    groups: list[list[int]],
    test_size: float,
    seed: int,
) -> tuple[list[int], list[int]]:
    groups_by_profile = defaultdict(list)
    for group in groups:
        profile = Counter(examples[index].profile for index in group).most_common(1)[0][0]
        groups_by_profile[profile].append(group)

    generator = random.Random(seed)
    train_indices = []
    test_indices = []
    for profile in sorted(groups_by_profile):
        profile_groups = groups_by_profile[profile]
        generator.shuffle(profile_groups)

        target = round(sum(len(group) for group in profile_groups) * test_size)
        taken = 0
        for group in profile_groups:
            if taken + len(group) / 2 <= target:
                test_indices.extend(group)
                taken += len(group)
            else:
                train_indices.extend(group)

    return sorted(train_indices), sorted(test_indices)


def encode_question(question: str) -> list[int]:
    if not question:
        raise ValueError("Question is empty")

    return list(question.encode("utf-8")) + [NEW_LINE_BYTE]


def format_bytes(records: list[list[int]], file_format: str) -> str:
    lines = [[str(byte) for byte in record] for record in records]
    if file_format == "txt":
        return "".join(" ".join(line) + "\n" for line in lines)
    if file_format == "csv":
        return ",\n".join(",".join(line) for line in lines) + "\n"
    return "[\n" + ",\n".join(", ".join(line) for line in lines) + "\n]\n"


def write_bytes(path: Path, records: list[list[int]], file_format: str) -> None:
    path.write_text(format_bytes(records, file_format), encoding="ascii", newline="\n")


def write_split(
    directory: Path, examples: list[Example], file_format: str
) -> None:
    directory.mkdir(parents=True, exist_ok=True)
    write_bytes(
        directory / f"questions.{file_format}",
        [encode_question(example.question) for example in examples],
        file_format,
    )
    for axis in AXES:
        write_bytes(
            directory / f"{axis}.{file_format}",
            [[getattr(example, axis)] for example in examples],
            file_format,
        )


def build_report(
    examples: list[Example],
    groups: list[list[int]],
    train: list[Example],
    test: list[Example],
    arguments: argparse.Namespace,
) -> str:
    lines = [
        "CRAG question classification data",
        f"source: {DATASET_URL}",
        f"seed: {arguments.seed}, test size: {arguments.test_size}, "
        f"near-duplicate similarity: {arguments.similarity}, "
        f"format: {arguments.format}",
        "",
        f"questions: {len(examples)} (train {len(train)}, test {len(test)}, "
        f"test share {len(test) / len(examples):.3f})",
    ]

    group_sizes = sorted((len(group) for group in groups), reverse=True)
    grouped = sum(size for size in group_sizes if size > 1)
    lines.append(
        f"near-duplicate groups: {sum(1 for size in group_sizes if size > 1)} "
        f"covering {grouped} questions, largest {group_sizes[0]}"
    )

    for axis, names in AXES.items():
        counts = Counter(getattr(example, axis) for example in examples)
        train_counts = Counter(getattr(example, axis) for example in train)
        test_counts = Counter(getattr(example, axis) for example in test)
        lines.append("")
        lines.append(f"{axis}:")
        lines.append(f"  {'label':<22}{'all':>6}{'share':>8}{'train':>7}{'test':>6}")
        for index, name in enumerate(names):
            lines.append(
                f"  {index} {name:<20}{counts[index]:>6}"
                f"{counts[index] / len(examples):>8.1%}"
                f"{train_counts[index]:>7}{test_counts[index]:>6}"
            )

    profiles = Counter(example.profile for example in examples)
    possible = len(DOMAINS) * len(TYPES) * len(DYNAMISMS)
    lines.append("")
    lines.append(
        f"profiles: {len(profiles)} of {possible} present, "
        f"{sum(1 for count in profiles.values() if count < 5)} with fewer than 5 "
        f"questions, mean {len(examples) / len(profiles):.1f} per present profile"
    )
    train_profiles = {example.profile for example in train}
    test_profiles = {example.profile for example in test}
    unseen = sum(1 for example in test if example.profile not in train_profiles)
    lines.append(
        f"test profiles: {len(test_profiles)}, test questions whose profile "
        f"never occurs in train: {unseen}"
    )

    return "\n".join(lines) + "\n"


def main() -> int:
    arguments = parse_arguments()
    data_dir = arguments.data_dir.resolve()

    raw_path = download(data_dir / "raw")
    print("Reading questions")
    examples = load_examples(raw_path)

    print("Grouping near-duplicate questions")
    groups = group_near_duplicates(examples, arguments.similarity)

    train_indices, test_indices = split_groups(
        examples, groups, arguments.test_size, arguments.seed
    )
    train = [examples[index] for index in train_indices]
    test = [examples[index] for index in test_indices]

    write_split(data_dir / "train", train, arguments.format)
    write_split(data_dir / "test", test, arguments.format)
    report = build_report(examples, groups, train, test, arguments)
    (data_dir / "report.txt").write_text(report, encoding="utf-8")

    print()
    print(report, end="")
    return 0


if __name__ == "__main__":
    sys.exit(main())
