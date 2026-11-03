"""Run a short Stockfish-versus-Stockfish command-line demonstration.

This optional Python helper is separate from the Qt application's C++ engine
integration. It requires the third-party ``python-chess`` package.
"""

import argparse
from pathlib import Path

import chess
import chess.engine


DEFAULT_ENGINE = Path(__file__).resolve().with_name(
    "stockfish-windows-x86-64-sse41-popcnt.exe"
)


def play_demo(engine_path: Path, max_plies: int, time_limit: float) -> None:
    board = chess.Board()

    with chess.engine.SimpleEngine.popen_uci(str(engine_path)) as engine:
        for _ in range(max_plies):
            if board.is_game_over():
                break

            result = engine.play(board, chess.engine.Limit(time=time_limit))
            if result.move is None:
                break

            board.push(result.move)
            print(f"{board.fullmove_number}. {result.move.uci()}")
            print(board, "\n")

    print(f"Stopped after {board.ply()} plies. Result: {board.result(claim_draw=True)}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--engine",
        type=Path,
        default=DEFAULT_ENGINE,
        help="path to a UCI-compatible chess engine (default: bundled Stockfish)",
    )
    parser.add_argument(
        "--max-plies",
        type=int,
        default=20,
        help="maximum number of half-moves to play (default: 20)",
    )
    parser.add_argument(
        "--time-limit",
        type=float,
        default=0.1,
        help="engine search time per move in seconds (default: 0.1)",
    )
    args = parser.parse_args()

    if args.max_plies < 1:
        parser.error("--max-plies must be at least 1")
    if args.time_limit <= 0:
        parser.error("--time-limit must be greater than 0")
    if not args.engine.is_file():
        parser.error(f"engine executable was not found: {args.engine}")

    play_demo(args.engine, args.max_plies, args.time_limit)


if __name__ == "__main__":
    main()
