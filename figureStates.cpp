#include "figureStates.h"

std::string getStateString(FigureState state) {
    switch (state) {
    case WHITE_KING: return "white_king";
    case WHITE_QUEEN: return "white_queen";
    case WHITE_ROOK: return "white_rook";
    case WHITE_BISHOP: return "white_bishop";
    case WHITE_KNIGHT: return "white_knight";
    case WHITE_PAWN: return "white_pawn";
    case BLACK_KING: return "black_king";
    case BLACK_QUEEN: return "black_queen";
    case BLACK_ROOK: return "black_rook";
    case BLACK_BISHOP: return "black_bishop";
    case BLACK_KNIGHT: return "black_knight";
    case BLACK_PAWN: return "black_pawn";
    case EMPTY: return "";
    }
    return "";
}

bool isWhitePiece(FigureState state) {
    return state == WHITE_KING || state == WHITE_QUEEN || state == WHITE_ROOK ||
           state == WHITE_BISHOP || state == WHITE_KNIGHT || state == WHITE_PAWN;
}

bool isBlackPiece(FigureState state) {
    return state == BLACK_KING || state == BLACK_QUEEN || state == BLACK_ROOK ||
           state == BLACK_BISHOP || state == BLACK_KNIGHT || state == BLACK_PAWN;
}

bool isOpponentPiece(FigureState state1, FigureState state2) {
    return (isWhitePiece(state1) && isBlackPiece(state2)) || (isBlackPiece(state1) && isWhitePiece(state2));
}
