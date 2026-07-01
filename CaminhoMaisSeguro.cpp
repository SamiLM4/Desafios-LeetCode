#include <algorithm>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
  // Função que verifica se existe um caminho utilizando
  // apenas células com distância >= limite
  bool can(vector<vector<int>> &dist, int limite) {
    int n = dist.size();

    // Se o início ou o fim não satisfazem o limite,
    // já sabemos que não existe caminho.
    if (dist[0][0] < limite || dist[n - 1][n - 1] < limite)
      return false;

    queue<pair<int, int>> q;

    vector<vector<bool>> vis(n, vector<bool>(n, false));

    q.push({0, 0});
    vis[0][0] = true;

    int dr[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};

    while (!q.empty()) {
      auto atual = q.front();
      q.pop();

      int r = atual.first;
      int c = atual.second;

      // Chegou ao destino
      if (r == n - 1 && c == n - 1)
        return true;

      for (int k = 0; k < 4; k++) {
        int nr = r + dr[k];
        int nc = c + dc[k];

        // Fora da matriz
        if (nr < 0 || nr >= n || nc < 0 || nc >= n)
          continue;

        // Já visitado
        if (vis[nr][nc])
          continue;

        // Essa célula não atende ao limite
        if (dist[nr][nc] < limite)
          continue;

        vis[nr][nc] = true;
        q.push({nr, nc});
      }
    }

    return false;
  }

  int maximumSafenessFactor(vector<vector<int>> &grid) {
    int n = grid.size();

    // Distância de cada célula ao ladrão mais próximo
    vector<vector<int>> dist(n, vector<int>(n, -1));

    queue<pair<int, int>> q;

    // Coloca todos os ladrões na fila
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        if (grid[i][j] == 1) {
          dist[i][j] = 0;
          q.push({i, j});
        }
      }
    }

    int dr[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};

    // Multi Source BFS
    while (!q.empty()) {
      auto atual = q.front();
      q.pop();

      int r = atual.first;
      int c = atual.second;

      for (int k = 0; k < 4; k++) {
        int nr = r + dr[k];
        int nc = c + dc[k];

        if (nr < 0 || nr >= n || nc < 0 || nc >= n)
          continue;

        if (dist[nr][nc] != -1)
          continue;

        dist[nr][nc] = dist[r][c] + 1;
        q.push({nr, nc});
      }
    }

    // Descobre o maior valor presente em dist
    int maior = 0;

    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        maior = max(maior, dist[i][j]);
      }
    }

    // Busca binária da resposta
    int esquerda = 0;
    int direita = maior;
    int resposta = 0;

    while (esquerda <= direita) {
      int meio = (esquerda + direita) / 2;

      if (can(dist, meio)) {
        resposta = meio;
        esquerda = meio + 1; // tenta um valor maior
      } else {
        direita = meio - 1; // tenta um valor menor
      }
    }

    return resposta;
  }
};