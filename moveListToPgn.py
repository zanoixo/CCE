import chess.pgn

game = "e2e4 4458481 15 e7e6 -1 0 b1c3 4559615 45 d7d5 -1 0 d2d4 3678734 38 h7h6 -1 0 g1f3 3937250 62 g8f6 -1 0 f1d3 3951126 75 c7c5 -1 0 e4d5 3889858 82 c5d4 -1 0 f3d4 3571758 108 e6d5 -1 0 e1g1 3940630 108 b8c6 -1 0 f1e1 3594355 106 f8e7 -1 0 d4c6 3711524 82 b7c6 -1 0 c3e2 3639597 71 c8d7 -1 0 e2d4 3815740 72 c6c5 -1 0 d4f5 4040769 88 d7f5 -1 0 d3f5 3944105 72 e8g8 -1 0 b2b3 3808739 56 f6e4 -1 0 c1b2 3935401 107 e4g5 -1 0 d1d3 3467550 114 a7a5 -1 0 a1d1 3623597 204 d5d4 -1 0 c2c3 3675063 205 f8e8 -1 0 c3d4 3415061 205 e7f6 -1 0 h2h4 3988192 168 g5e6 -1 0 f5e6 3695566 162 f7e6 -1 0 d3e3 4212166 165 d8b8 -1 0 e3h3 3610540 162 a5a4 -1 0 e1e6 3467607 177 a4b3 -1 0 d4c5 3800528 251 b3a2 -1 0 b2f6 3268649 420 g8h7 -1 0 h3f5 3236536 902 h7h8 -1 0 f6g7 3321926 24988 h8g7 -1 0 e6g6 3058766 24994 g7h7 -1 0 f5g5 3970342 24997 h6g5 -1 0 d1d7 2797582 24993 h7g6 -1 0 d7d8 4293967 24997 a2a1r -1 0 d8d1 10350 -24997"

log = game.split(" ")

moves = [log[i] for i in range(0, len(log), 3)]

board = chess.Board()

game = chess.pgn.Game()
game.headers["Event"] = "CCE game"
game.headers["White"] = "White"
game.headers["Black"] = "Black"
game.headers["Result"] = "*"

node = game

for uci in moves:
    move = chess.Move.from_uci(uci)

    if move not in board.legal_moves:
        raise ValueError(
            f"Illegal move: {uci} "
            f"after position {board.fen()}"
        )

    node = node.add_variation(move)
    board.push(move)

#with open("game.pgn", "w") as file:
#    print(game, file=file)

print(game)

print("Final position:", board.fen())
