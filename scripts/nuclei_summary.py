#!/usr/bin/env python3
"""Create a compact vulnerability summary from Nuclei JSONL output."""
import argparse
import csv
import json
from collections import Counter
from pathlib import Path

SEVERITY_ORDER = {"critical": 0, "high": 1, "medium": 2, "low": 3, "info": 4, "unknown": 5}


def load_jsonl(path: Path):
    findings = []
    with path.open("r", encoding="utf-8") as fh:
        for line_no, line in enumerate(fh, 1):
            line = line.strip()
            if not line:
                continue
            try:
                item = json.loads(line)
            except json.JSONDecodeError as exc:
                print(f"[warn] line {line_no}: invalid JSON: {exc}")
                continue
            info = item.get("info") or {}
            classification = info.get("classification") or {}
            findings.append({
                "severity": str(info.get("severity", "unknown")).lower(),
                "name": info.get("name") or item.get("template-id") or "Unnamed finding",
                "template_id": item.get("template-id", ""),
                "matched_at": item.get("matched-at") or item.get("host") or "",
                "type": item.get("type", ""),
                "tags": ",".join(info.get("tags") or []),
                "cwe": ",".join(str(x) for x in (classification.get("cwe-id") or [])),
                "cvss_score": classification.get("cvss-score", ""),
            })
    return findings


def write_csv(findings, path: Path):
    fields = ["severity", "name", "template_id", "matched_at", "type", "tags", "cwe", "cvss_score"]
    with path.open("w", newline="", encoding="utf-8-sig") as fh:
        writer = csv.DictWriter(fh, fieldnames=fields)
        writer.writeheader()
        writer.writerows(findings)


def main():
    parser = argparse.ArgumentParser(description="Summarize Nuclei JSONL findings")
    parser.add_argument("input", type=Path, help="Path to Nuclei JSONL output")
    parser.add_argument("--csv", type=Path, help="Optional CSV report path")
    args = parser.parse_args()

    findings = load_jsonl(args.input)
    findings.sort(key=lambda x: (SEVERITY_ORDER.get(x["severity"], 99), x["name"]))
    counts = Counter(x["severity"] for x in findings)

    print("Nuclei findings summary")
    print("=" * 60)
    print(f"Total: {len(findings)}")
    for sev in ["critical", "high", "medium", "low", "info", "unknown"]:
        if counts[sev]:
            print(f"{sev.upper():8} {counts[sev]}")

    if findings:
        print("\nFindings")
        print("-" * 60)
        for i, f in enumerate(findings, 1):
            print(f"{i:02}. [{f['severity'].upper()}] {f['name']}")
            if f["matched_at"]:
                print(f"    target: {f['matched_at']}")
            if f["template_id"]:
                print(f"    template: {f['template_id']}")
            if f["cwe"] or f["cvss_score"]:
                print(f"    CWE: {f['cwe'] or '-'} | CVSS: {f['cvss_score'] or '-'}")

    if args.csv:
        args.csv.parent.mkdir(parents=True, exist_ok=True)
        write_csv(findings, args.csv)
        print(f"\nCSV written to: {args.csv}")


if __name__ == "__main__":
    main()
