import chess
import chess.engine

# Set up the board and engine
board = chess.Board()
engine = chess.engine.SimpleEngine.popen_uci("F:\projects\MyChessProject\stockfish-windows-x86-64-sse41-popcnt.exe")

# Function to get the best move from Stockfish
def get_best_move(board, time_limit=0.1):
    result = engine.play(board, chess.engine.Limit(time=time_limit))
    return result.move

# Function to update the board from FEN
def update_board_from_fen(fen):
    board.set_fen(fen)
    print(board)

# Example game loop
while not board.is_game_over():
    if board.turn == chess.WHITE:
        # White move (Stockfish)
        move = get_best_move(board)
    else:
        # Black move (Stockfish)
        move = get_best_move(board)

    board.push(move)
    print(board)
    # Update the board with the new FEN
    update_board_from_fen(board.fen())

engine.quit()
