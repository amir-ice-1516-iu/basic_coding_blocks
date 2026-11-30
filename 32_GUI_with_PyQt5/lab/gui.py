"""Optional Qt model/view adapter. No hardware or broker connection."""
import sys
from PyQt5.QtCore import QAbstractTableModel, QModelIndex, Qt
from PyQt5.QtWidgets import QApplication, QTableView
from block import Reading, table_rows


class ReadingModel(QAbstractTableModel):
    headers = ("Sensor", "Value", "Status")

    def __init__(self, readings):
        super().__init__()
        self.rows = table_rows(readings)

    def rowCount(self, parent=QModelIndex()):
        return 0 if parent.isValid() else len(self.rows)

    def columnCount(self, parent=QModelIndex()):
        return 0 if parent.isValid() else len(self.headers)

    def data(self, index, role=Qt.DisplayRole):
        if role == Qt.DisplayRole and index.isValid():
            row, col = index.row(), index.column()
            if 0 <= row < len(self.rows) and 0 <= col < len(self.headers):
                return self.rows[row][col]
        return None

    def headerData(self, section, orientation, role=Qt.DisplayRole):
        if role == Qt.DisplayRole and orientation == Qt.Horizontal:
            if 0 <= section < len(self.headers):
                return self.headers[section]
        return super().headerData(section, orientation, role)


def main() -> int:
    app = QApplication(sys.argv)
    view = QTableView()
    model = ReadingModel([Reading("pump-A", 18.5, True), Reading("pump-B", None)])
    view.setModel(model)
    view.setWindowTitle("Sensor table · offline demo")
    view.resize(440, 170)
    view.show()
    return app.exec_()


if __name__ == "__main__":
    raise SystemExit(main())
