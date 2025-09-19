#include "chesspiece.h"
#include<QString>

ChessPiece::ChessPiece(FigureState state) : state(state) {}

FigureState ChessPiece::getState() const {
    return state;
}

void ChessPiece::setState(FigureState state) {
    this->state = state;
}

QString ChessPiece::getStateString() const {
    switch (state) {
    case FigureState::EMPTY: return "empty";
    case FigureState::WHITE_PAWN: return "white_pawn";
    case FigureState::WHITE_ROOK: return "white_rook";
    case FigureState::WHITE_BISHOP: return "white_bishop";
    case FigureState::WHITE_KNIGHT: return "white_knight";
    case FigureState::WHITE_QUEEN: return "white_queen";
    case FigureState::WHITE_KING: return "white_king";
    case FigureState::BLACK_PAWN: return "black_pawn";
    case FigureState::BLACK_ROOK: return "black_rook";
    case FigureState::BLACK_BISHOP: return "black_bishop";
    case FigureState::BLACK_KNIGHT: return "black_knight";
    case FigureState::BLACK_QUEEN: return "black_queen";
    case FigureState::BLACK_KING: return "black_king";
    default: return "unknown";
    }
}
