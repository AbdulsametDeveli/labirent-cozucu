#ifndef KONUM_HPP
#define KONUM_HPP

// Sıra saat yönündedir: aşağı ilerleyen biri sağa döndüğünde sola ilerler.
enum Yon { ASAGI = 0, SOL = 1, YUKARI = 2, SAG = 3 };

struct Konum {
    int satir;
    int sutun;
    Yon yon;  // bu hücreye hangi yönde ilerlerken gelindi

    Konum();
    Konum(int satir, int sutun, Yon yon = ASAGI);

    Konum komsu(Yon y) const;  // y yönünde bir adım ötedeki hücre
    Yon tersYon() const;
    bool ayniYer(const Konum& diger) const;
};

Yon dondur(Yon y, int saatYonundaAdim);  // 90 derecelik adımlarla döndürür

#endif
