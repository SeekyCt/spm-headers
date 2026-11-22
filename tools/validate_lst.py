"""
Simple tool to check rel addresses aren't listed as absolute
"""

from dataclasses import dataclass
from sys import argv, exit
from typing import TypeAlias

Symbol: TypeAlias = "DolSymbol | RelSymbol"


@dataclass
class DolSymbol:
    """Container for a symbol in a dol file"""

    addr: int
    name: str

    def __lt__(self, other: object) -> bool:
        if isinstance(other, DolSymbol):
            return self.addr < other.addr
        elif isinstance(other, RelSymbol):
            return True
        else:
            return NotImplemented

    def __str__(self) -> str:
        return hex(self.addr)


@dataclass
class RelSymbol:
    """Container for a symbol in a rel file"""

    module_id: int
    section_id: int
    offset: int
    name: str

    def _tuple(self) -> tuple[int, int, int]:
        return (self.module_id, self.section_id, self.offset)

    def __lt__(self, other: object) -> bool:
        if isinstance(other, DolSymbol):
            return False
        elif isinstance(other, RelSymbol):
            return self._tuple() < other._tuple()
        else:
            return NotImplemented

    def __str__(self) -> str:
        return f"({self.module_id}, {self.section_id}, {self.offset:x})"


def load_lst(filename: str) -> list[Symbol]:
    """Parses an LST symbol map"""

    # Load LST
    with open(filename) as f:
        lines = f.readlines()

    # Parse lines
    symbols: list[Symbol] = []
    for i, line in enumerate(lines):
        # Ignore comments and whitespace
        line = line.strip()
        if line.startswith("/") or len(line) == 0:
            continue

        # Try parse
        try:
            # Dol - addr:name
            # Rel - moduleId,sectionId,offset:name
            colon_parts = [s.strip() for s in line.split(":")]
            other, name = colon_parts
            comma_parts = [s.strip() for s in other.split(',')]
            if len(comma_parts) == 1:
                addr, = comma_parts
                symbols.append(
                    DolSymbol(
                        int(addr, 16),
                        name
                    )
                )
            else:
                module_id, section_id, offset = comma_parts
                symbols.append(
                    RelSymbol(
                        int(module_id, 0),
                        int(section_id, 0),
                        int(offset, 16),
                        name
                    )
                )
                # ignore rel symbols
        except Exception as e:  # noqa: BLE001
            raise Exception(f"Error on line {i+1}: {e}")  # noqa: TRY002

    return symbols


def check_absolute_rel_syms(symbols: list[Symbol]) -> bool:
    rel_errors: list[DolSymbol] = []
    for sym in symbols:
        if isinstance(sym, DolSymbol) and sym.addr > 0x80c0_0000:
            rel_errors.append(sym)

    for sym in rel_errors:
        print(
            f"Absolute address used for rel symbol {sym.name} ({sym.addr:x})"
        )

    return len(rel_errors) > 0


def check_order_errors(symbols: list[Symbol]) -> bool:
    if len(symbols) == 0:
        return False

    order_errors: list[tuple[Symbol, Symbol]] = []
    last = symbols[0]
    for sym in symbols[1:]:
        if sym < last:
            order_errors.append((last, sym))
        last = sym

    for (last, sym) in order_errors:
        print(f"Unsorted symbols {last} {sym}")

    return len(order_errors) > 0


if __name__ == "__main__":
    fail = False

    symbols = load_lst(argv[1])

    fail = check_absolute_rel_syms(symbols) or fail

    fail = check_order_errors(symbols) or fail

    if fail:
        print("Invalid lst", argv[1])
        exit(1)
