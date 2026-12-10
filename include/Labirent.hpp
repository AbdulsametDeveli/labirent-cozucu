#ifndef LABIRENT_HPP
#define LABIRENT_HPP

#include <functional>
#include <string>
#include <vector>

#include "Konum.hpp"
#include "Stack.hpp"

struct Istatistik {
    long adim = 0;         // ileri atılan adım sayısı
    long geriDonus = 0;    // çıkmazdan geri dönülen adım sayısı
    long yolUzunlugu = 0;  // bulunan yoldaki hücre sayısı
};

class Labirent {
public:
    // Haritayı dosyadan okur: '#' duvar, diğer her karakter boş hücre.
    explicit Labirent(const std::string& dosyaYolu);

    int yukseklik() const { return static_cast<int>(harita_.size()); }
    int genislik() const { return genislik_; }

    // Dış kenardaki boşlukları bulur: ilki giriş, sonuncusu çıkış olur.
    void girisCikisBul();
    void girisCikisAyarla(const Konum& giris, const Konum& cikis);
    const Konum& giris() const { return giris_; }
    const Konum& cikis() const { return cikis_; }

    // Yığıtla derinlik öncelikli arama; her adımdan sonra adimSonrasi çağrılır.
    bool coz(const std::function<void(const Labirent&)>& adimSonrasi = nullptr);

    std::string ciz(bool renkli) const;
    const Istatistik& istatistik() const { return ist_; }

private:
    enum Hucre : char { BOS, YOL, CIKMAZ };

    bool icinde(int satir, int sutun) const;
    bool gecilebilir(const Konum& k) const;
    Yon iceriBakanYon(const Konum& k) const;

    std::vector<std::string> harita_;
    std::vector<std::vector<Hucre>> durum_;
    int genislik_ = 0;
    Konum giris_, cikis_, mevcut_;
    Stack<Konum> yigit_;
    Istatistik ist_;
};

#endif
