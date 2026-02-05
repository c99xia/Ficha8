#pragma once
class Ponto {
public:
    Ponto(int cx, int cy);
    ~Ponto();
    void mostra() const;
private:
    int x, y;
};
