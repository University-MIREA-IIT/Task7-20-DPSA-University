#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>

using namespace std;

// Направления для хода коня
const int knight_moves[8][2] = { {-2, -1}, {-1, -2}, {1, -2}, {2, -1},
                                 {2, 1}, {1, 2}, {-1, 2}, {-2, 1} };

// Направления для хода короля
const int king_moves[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1},
                               {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };

// Преобразование координат с буквенно-цифрового представления в индекс
int pos_to_index(const string& pos) {
    return (pos[1] - '1') * 8 + (pos[0] - 'A');
}

// BFS для поиска минимального числа ходов для коня или короля
vector<int> bfs(int start, const int moves[8][2], int size = 8) {
    vector<int> dist(size * size, -1); // Массив расстояний
    queue<int> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        int x = current / size;
        int y = current % size;

        for (int i = 0; i < 8; ++i) {
            int nx = x + moves[i][0];
            int ny = y + moves[i][1];
            if (nx >= 0 && nx < size && ny >= 0 && ny < size) {
                int next_pos = nx * size + ny;
                if (dist[next_pos] == -1) { // Если клетка не посещена
                    dist[next_pos] = dist[current] + 1;
                    q.push(next_pos);
                }
            }
        }
    }

    return dist;
}

// Основная функция для нахождения минимального количества ходов
int solve(const vector<string>& pieces) {
    int size = 8;
    vector<int> pieces_indices;

    // Преобразуем координаты фигур в индексы
    for (const string& pos : pieces) {
        pieces_indices.push_back(pos_to_index(pos));
    }

    // Рассчитываем минимальные расстояния для каждой фигуры
    vector<vector<int>> knight_distances;
    vector<vector<int>> king_distances;

    // Для каждой фигуры считаем минимальные расстояния до всех клеток
    for (int i = 0; i < pieces_indices.size(); ++i) {
        knight_distances.push_back(bfs(pieces_indices[i], knight_moves));
        king_distances.push_back(bfs(pieces_indices[i], king_moves));
    }

    int min_moves = INT_MAX;

    // Проверяем все клетки на доске
    for (int target = 0; target < size * size; ++target) {
        int total_moves = 0;
        for (int i = 0; i < pieces_indices.size(); ++i) {
            int knight_move = knight_distances[i][target];
            int king_move = king_distances[i][target];
            if (knight_move != -1 && king_move != -1) {
                total_moves += min(knight_move, king_move);
            }
            else {
                total_moves += max(knight_move, king_move);
            }
        }
        min_moves = min(min_moves, total_moves);
    }

    return min_moves;
}

int main() {
    // Ввод данных
    string input;
    cin >> input;

    // Разделяем строку на отдельные координаты
    vector<string> pieces;
    for (size_t i = 0; i < input.size(); i += 2) {
        pieces.push_back(input.substr(i, 2));
    }

    // Вывод результата
    cout << solve(pieces) << endl;

    return 0;
}