// optimized code

#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
constexpr int kInf = 100;
constexpr std::array<int, 9> kMoveOrder = {4, 0, 2, 6, 8, 1, 3, 5, 7};
constexpr std::array<bool, 512> makeWinTable() {
    constexpr std::array<std::uint16_t, 8> kWinMasks = {
        0x007, 0x038, 0x1C0,
        0x049, 0x092, 0x124,
        0x111, 0x054
    };

    std::array<bool, 512> table{};
    for (std::uint16_t mask = 0; mask < 512; ++mask) {
        for (std::uint16_t win : kWinMasks) {
            if ((mask & win) == win) {
                table[mask] = true;
                break;
            }
        }
    }
    return table;
}
constexpr std::array<bool, 512> kWinTable = makeWinTable();
int negamax(std::uint16_t cur, std::uint16_t opp, int emptyCount, int alpha, int beta) {
    if (kWinTable[opp]) {
        return -(emptyCount + 1);
    }
    if (emptyCount == 0) {
        return 0;
    }
    const std::uint16_t occupied = static_cast<std::uint16_t>(cur | opp);
    int best = -kInf;
    for (int idx : kMoveOrder) {
        const std::uint16_t bit = static_cast<std::uint16_t>(1u << idx);
        if (occupied & bit) continue;
        const int score = -negamax(
            opp, static_cast<std::uint16_t>(cur | bit), emptyCount - 1, -beta, -alpha);
        if (score > best) best = score;
        if (best > alpha) alpha = best;
        if (alpha >= beta) break;
    }
    return best;
}

}

std::pair<int, int> findBestMove(const std::vector<std::vector<char>>& board, char player = 'X') {
    if (player != 'X' && player != 'O') {
        throw std::invalid_argument("Player must be 'X' or 'O'.");
    }
    if (board.size() != 3) {
        throw std::invalid_argument("Board must be 3x3.");
    }
    std::uint16_t xMask = 0;
    std::uint16_t oMask = 0;
    int emptyCount = 0;
    for (int r = 0; r < 3; ++r) {
        if (board[r].size() != 3) {
            throw std::invalid_argument("Board must be 3x3.");
        }
        for (int c = 0; c < 3; ++c) {
            const std::uint16_t bit = static_cast<std::uint16_t>(1u << (r * 3 + c));
            const char cell = board[r][c];
            if (cell == 'X') {
                xMask |= bit;
            } else if (cell == 'O') {
                oMask |= bit;
            } else if (cell == '_') {
                ++emptyCount;
            } else {
                throw std::invalid_argument("Invalid board character; expected 'X', 'O', or '_'.");
            }
        }
    }
    if (emptyCount == 0 || kWinTable[xMask] || kWinTable[oMask]) {
        return {-1, -1};
    }
    const std::uint16_t curMask = (player == 'X') ? xMask : oMask;
    const std::uint16_t oppMask = (player == 'X') ? oMask : xMask;
    const std::uint16_t occupied = static_cast<std::uint16_t>(curMask | oppMask);
    int alpha = -kInf;
    std::pair<int, int> bestMove = {-1, -1};
    for (int idx : kMoveOrder) {
        const std::uint16_t bit = static_cast<std::uint16_t>(1u << idx);
        if (occupied & bit) continue;

        const int score = -negamax(
            oppMask, static_cast<std::uint16_t>(curMask | bit), emptyCount - 1, -kInf, -alpha);
        if (score > alpha) {
            alpha = score;
            bestMove = {idx / 3, idx % 3};
            if (alpha == emptyCount) break;
        }
    }
    return bestMove;
}

int main() {
    const std::vector<std::vector<char>> board = {
        {'X', 'O', 'X'},
        {'O', 'O', '_'},
        {'_', '_', '_'}
    };
    const std::pair<int, int> bestMove = findBestMove(board);
    if (bestMove.first != -1) {
        std::cout << "The best move is: Row = " << bestMove.first
                  << ", Col = " << bestMove.second << '\n';
    } else {
        std::cout << "No valid moves available.\n";
    }
    return 0;
}
