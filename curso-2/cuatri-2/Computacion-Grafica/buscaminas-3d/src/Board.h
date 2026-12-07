#pragma once
#include <vector>
#include <cstdlib>
#include <ctime>
#include <queue>

struct Casilla {
    bool mina      = false;
    bool revelada  = false;
    bool bandera   = false;
    bool explotada = false;
    int  numVecinas = 0;
};

enum class GameState { PLAYING, WIN, LOSE };

class Board {
public:
    int       cols, rows;
    int       totalMinas;
    GameState state = GameState::PLAYING;
    std::vector<std::vector<Casilla>> grid;

    Board(int c = 10, int r = 10, int minas = 15)
        : cols(c), rows(r), totalMinas(minas)
    {
        reset();
    }

    void reset()
    {
        state        = GameState::PLAYING;
        primerClick  = true;                          // <-- NUEVO
        grid.assign(rows, std::vector<Casilla>(cols));
        // Las minas se colocan en el primer revelar()
    }

    void revelar(int r, int c)
    {
        if (state != GameState::PLAYING) return;
        if (!enRango(r, c))             return;
        if (grid[r][c].revelada)        return;
        if (grid[r][c].bandera)         return;

        // ── Primer click: generar minas evitando (r,c) y sus vecinas ──
        if (primerClick) {                            // <-- NUEVO BLOQUE
            generarMinas(r, c);
            primerClick = false;
        }

        grid[r][c].revelada = true;

        if (grid[r][c].mina) {
            grid[r][c].explotada = true;
            revelarTodasMinas();
            state = GameState::LOSE;
            return;
        }

        if (grid[r][c].numVecinas == 0) {
            std::queue<std::pair<int,int>> q;
            q.push({r, c});
            while (!q.empty()) {
                auto [cr, cc] = q.front();
                q.pop();
                for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = cr + dr, nc = cc + dc;
                    if (!enRango(nr, nc)) continue;
                    Casilla &n = grid[nr][nc];
                    if (n.revelada || n.bandera || n.mina) continue;
                    n.revelada = true;
                    if (n.numVecinas == 0)
                        q.push({nr, nc});
                }
            }
        }

        comprobarVictoria();
    }

    void toggleBandera(int r, int c)
    {
        if (state != GameState::PLAYING) return;
        if (!enRango(r, c))             return;
        if (grid[r][c].revelada)        return;
        grid[r][c].bandera = !grid[r][c].bandera;
        comprobarVictoria();
    }

    Casilla&       get(int r, int c)       { return grid[r][c]; }
    const Casilla& get(int r, int c) const { return grid[r][c]; }

private:
    bool primerClick = true;                          // <-- NUEVO

    // ── Genera minas evitando la casilla inicial y sus 8 vecinas ────
    void generarMinas(int safeR, int safeC)           // <-- NUEVO MÉTODO
    {
        // Construir conjunto de casillas prohibidas
        auto esSegura = [&](int r, int c) {
            return std::abs(r - safeR) <= 1 && std::abs(c - safeC) <= 1;
        };

        srand((unsigned)time(nullptr));
        int colocadas = 0;
        while (colocadas < totalMinas) {
            int r = rand() % rows;
            int c = rand() % cols;
            if (!grid[r][c].mina && !esSegura(r, c)) {
                grid[r][c].mina = true;
                ++colocadas;
            }
        }

        // Calcular vecinas ahora que las minas están fijas
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (!grid[r][c].mina)
                    grid[r][c].numVecinas = contarMinas(r, c);
    }

    bool enRango(int r, int c) const {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

    int contarMinas(int r, int c) const {
        int cnt = 0;
        for (int dr = -1; dr <= 1; ++dr)
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (enRango(nr, nc) && grid[nr][nc].mina)
                    ++cnt;
            }
        return cnt;
    }

    void revelarTodasMinas() {
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (grid[r][c].mina)
                    grid[r][c].revelada = true;
    }

    void comprobarVictoria() {
        int celdasReveladas = 0;
        int celdasSeguras   = rows * cols - totalMinas;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (grid[r][c].revelada && !grid[r][c].mina)
                    ++celdasReveladas;
        if (celdasReveladas == celdasSeguras)
            state = GameState::WIN;
    }
};