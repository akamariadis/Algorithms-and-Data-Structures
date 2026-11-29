// optimized code

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

struct Node {
    int id;
    int fCost;
    int gCost;
    bool operator>(const Node& other) const {
        if (fCost != other.fCost) return fCost > other.fCost;
        return gCost < other.gCost;
    }
};

std::vector<int> aStar(const std::vector<std::vector<int>>& graph,
                       int start, int goal, int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Grid dimensions must be positive.");
    }
    if (rows > std::numeric_limits<int>::max() / cols) {
        throw std::overflow_error("Grid dimensions overflow int.");
    }

    const int totalNodes = rows * cols;
    if (graph.size() < static_cast<std::size_t>(totalNodes)) {
        throw std::invalid_argument("Graph size is smaller than rows * cols.");
    }
    if (start < 0 || start >= totalNodes || goal < 0 || goal >= totalNodes) {
        throw std::out_of_range("Start or goal node is out of bounds.");
    }
    if (start == goal) {
        return {start};
    }

    const int goalRow = goal / cols;
    const int goalCol = goal % cols;
    auto heuristic = [cols, goalRow, goalCol](int node) noexcept -> int {
        return std::abs(node / cols - goalRow) + std::abs(node % cols - goalCol);
    };

    constexpr int kInf = std::numeric_limits<int>::max();
    std::vector<int> gCosts(totalNodes, kInf);
    std::vector<int> parents(totalNodes, -1);

    std::vector<Node> heapStorage;
    heapStorage.reserve(static_cast<std::size_t>(rows + cols) * 2);
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq(
        std::greater<Node>{}, std::move(heapStorage));

    gCosts[start] = 0;
    pq.push({start, heuristic(start), 0});

    while (!pq.empty()) {
        const Node current = pq.top();
        pq.pop();
        if (current.gCost > gCosts[current.id]) continue;
        if (current.id == goal) {
            std::vector<int> path;
            path.reserve(static_cast<std::size_t>(current.gCost) + 1);
            for (int node = goal; node != -1; node = parents[node]) {
                path.push_back(node);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        const int tentativeG = current.gCost + 1;
        for (int neighbor : graph[current.id]) {
            if (neighbor < 0 || neighbor >= totalNodes) {
                throw std::out_of_range("Neighbor node ID is out of bounds.");
            }
            if (tentativeG < gCosts[neighbor]) {
                parents[neighbor] = current.id;
                gCosts[neighbor] = tentativeG;
                pq.push({neighbor, tentativeG + heuristic(neighbor), tentativeG});
            }
        }
    }

    return {};
}

int main() {
    constexpr int rows = 5;
    constexpr int cols = 5;
    constexpr int start = 0;
    constexpr int goal = 24;
    std::vector<std::vector<int>> graph(rows * cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            const int currentNode = i * cols + j;
            auto& adj = graph[currentNode];
            adj.reserve(4);
            if (i > 0)        adj.push_back((i - 1) * cols + j);
            if (i < rows - 1) adj.push_back((i + 1) * cols + j);
            if (j > 0)        adj.push_back(i * cols + j - 1);
            if (j < cols - 1) adj.push_back(i * cols + j + 1);
        }
    }
    const std::vector<int> path = aStar(graph, start, goal, rows, cols);
    if (!path.empty()) {
        std::cout << "Path: ";
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (i > 0) std::cout << ' ';
            std::cout << path[i];
        }
        std::cout << '\n';
    } else {
        std::cout << "No path found!\n";
    }

    return 0;
}
