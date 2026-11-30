"""Suppress duplicates within a bounded least-recently-used event window."""

from collections import OrderedDict


class RecentEvents:
    """Remember IDs and return True only for an ID outside the current window."""

    def __init__(self, capacity: int) -> None:
        if type(capacity) is not int or capacity <= 0:
            raise ValueError("capacity must be a positive integer")
        self._capacity = capacity
        self._ids: OrderedDict[str, None] = OrderedDict()

    def observe(self, event_id: str) -> bool:
        """A repeated observation moves the ID to most-recent use."""
        if not isinstance(event_id, str) or not 1 <= len(event_id) <= 64:
            raise ValueError("event_id must be a nonempty string of at most 64 characters")
        if event_id in self._ids:
            self._ids.move_to_end(event_id)
            return False
        self._ids[event_id] = None
        if len(self._ids) > self._capacity:
            self._ids.popitem(last=False)
        return True

    def __len__(self) -> int:
        return len(self._ids)


def main() -> None:
    events = RecentEvents(2)
    for event_id in ("sensor-1", "sensor-2", "sensor-1", "sensor-3", "sensor-2"):
        print(f"{event_id}: {'new' if events.observe(event_id) else 'repeat'}")


if __name__ == "__main__":
    main()
