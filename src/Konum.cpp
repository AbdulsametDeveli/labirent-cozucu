#include "Konum.hpp"

Konum::Konum() : satir(0), sutun(0), yon(ASAGI) {}

Konum::Konum(int satir, int sutun, Yon yon) : satir(satir), sutun(sutun), yon(yon) {}

Konum Konum::komsu(Yon y) const {
    switch (y) {
        case ASAGI:  return Konum(satir + 1, sutun, y);
        case YUKARI: return Konum(satir - 1, sutun, y);
        case SOL:    return Konum(satir, sutun - 1, y);
        default:     return Konum(satir, sutun + 1, y);
    }
}

Yon Konum::tersYon() const {
    return dondur(yon, 2);
}

bool Konum::ayniYer(const Konum& diger) const {
    return satir == diger.satir && sutun == diger.sutun;
}

Yon dondur(Yon y, int saatYonundaAdim) {
    return static_cast<Yon>(((static_cast<int>(y) + saatYonundaAdim) % 4 + 4) % 4);
}
