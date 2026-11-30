"""Bounded, deterministic keyword triage for operator notes."""
from collections import Counter
import re
import unicodedata

WORD = re.compile(r"[^\W_]+", re.UNICODE)
RULES = {
    "network": frozenset({"offline", "disconnect", "timeout"}),
    "power": frozenset({"brownout", "battery", "voltage"}),
    "storage": frozenset({"disk", "filesystem", "corrupt"}),
}


def classify(note: str) -> tuple[str | None, dict[str, int]]:
    """Return the unique top label, or None for ties and unknown notes."""
    if not isinstance(note, str):
        raise TypeError("note must be a string")
    if len(note) > 4096:
        raise ValueError("note exceeds 4096 characters")
    normalized = unicodedata.normalize("NFKC", note).casefold()
    tokens = Counter(WORD.findall(normalized))
    scores = {label: sum(token in tokens for token in words)
              for label, words in RULES.items()}
    top = max(scores.values())
    winners = [label for label, score in scores.items() if score == top]
    return (winners[0] if top > 0 and len(winners) == 1 else None), scores


if __name__ == "__main__":
    for note in ["Modem timeout: link offline", "Battery voltage dropped", "Disk offline"]:
        label, _ = classify(note)
        print(f"{note} => {label or 'needs review'}")
