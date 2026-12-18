import io
import re
import chess.pgn

pgn = """1. e4 a6 2. Qh5 h6 3. Bc4 b5 4. Qxh6
"""

pgn = re.sub(r"\{[^}]*\}", "", pgn)

game = chess.pgn.read_game(io.StringIO(pgn))
board = game.board()

moves = []
for move in game.mainline_moves():
    moves.append(move.uci())
    board.push(move)

print("position startpos moves", " ".join(moves))