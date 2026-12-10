#include "Labirent.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>

namespace {
const char* const RENK_DUVAR = "\x1b[90m";
const char* const RENK_YOL = "\x1b[32m";
const char* const RENK_CIKMAZ = "\x1b[31m";
const char* const RENK_FARE = "\x1b[1;33m";
const char* const RENK_CIKIS = "\x1b[1;36m";
const char* const RENK_SIFIRLA = "\x1b[0m";
}

Labirent::Labirent(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya) throw std::runtime_error("Harita dosyasi acilamadi: " + dosyaYolu);

    std::string satir;
    while (std::getline(dosya, satir)) {
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();  // Windows satır sonu
        harita_.push_back(satir);
        if (static_cast<int>(satir.size()) > genislik_) genislik_ = static_cast<int>(satir.size());
    }
    while (!harita_.empty() && harita_.back().find_first_not_of(' ') == std::string::npos)
        harita_.pop_back();  // sondaki boş satırlar
    if (harita_.empty()) throw std::runtime_error("Harita bos: " + dosyaYolu);

    for (auto& s : harita_) s.resize(genislik_, ' ');  // kısa satırları tamamla
    durum_.assign(yukseklik(), std::vector<Hucre>(genislik_, BOS));
}

bool Labirent::icinde(int satir, int sutun) const {
    return satir >= 0 && satir < yukseklik() && sutun >= 0 && sutun < genislik_;
}

bool Labirent::gecilebilir(const Konum& k) const {
    // Harita dışı da duvar sayılır; fare labirentten dışarı çıkamaz.
    return icinde(k.satir, k.sutun) && harita_[k.satir][k.sutun] != '#';
}

Yon Labirent::iceriBakanYon(const Konum& k) const {
    if (k.satir == 0) return ASAGI;
    if (k.satir == yukseklik() - 1) return YUKARI;
    if (k.sutun == 0) return SAG;
    return SOL;
}

void Labirent::girisCikisBul() {
    std::vector<Konum> acikliklar;
    for (int r = 0; r < yukseklik(); ++r) {
        for (int c = 0; c < genislik_; ++c) {
            bool kenar = r == 0 || c == 0 || r == yukseklik() - 1 || c == genislik_ - 1;
            if (kenar && harita_[r][c] != '#') acikliklar.push_back(Konum(r, c));
        }
    }
    if (acikliklar.size() < 2)
        throw std::runtime_error("Haritanin kenarinda en az iki bosluk (giris ve cikis) olmali.");
    girisCikisAyarla(acikliklar.front(), acikliklar.back());
}

void Labirent::girisCikisAyarla(const Konum& giris, const Konum& cikis) {
    if (!gecilebilir(giris) || !gecilebilir(cikis))
        throw std::runtime_error("Giris ve cikis bos hucrelerde olmali.");
    giris_ = Konum(giris.satir, giris.sutun, iceriBakanYon(giris));
    cikis_ = cikis;
}

bool Labirent::coz(const std::function<void(const Labirent&)>& adimSonrasi) {
    // Denenecek yön sırası: önce düz, sonra sağa, sonra sola dön.
    // Geri dönüş yığıtla yapıldığı için ters yön denenmez.
    static const int DENEME_SIRASI[] = {0, 1, 3};

    for (auto& satir : durum_) std::fill(satir.begin(), satir.end(), BOS);
    yigit_.makeEmpty();
    ist_ = Istatistik();

    mevcut_ = giris_;
    durum_[giris_.satir][giris_.sutun] = YOL;
    yigit_.push(giris_);
    if (adimSonrasi) adimSonrasi(*this);

    while (!yigit_.isEmpty()) {
        const Konum k = yigit_.top();
        if (k.ayniYer(cikis_)) {
            ist_.yolUzunlugu = static_cast<long>(yigit_.size());
            return true;
        }

        bool ilerledi = false;
        for (int adim : DENEME_SIRASI) {
            Konum yeni = k.komsu(dondur(k.yon, adim));
            if (gecilebilir(yeni) && durum_[yeni.satir][yeni.sutun] == BOS) {
                durum_[yeni.satir][yeni.sutun] = YOL;
                yigit_.push(yeni);
                mevcut_ = yeni;
                ++ist_.adim;
                ilerledi = true;
                break;
            }
        }

        if (!ilerledi) {  // çıkmaz: bu hücreyi işaretle ve bir önceki hücreye dön
            durum_[k.satir][k.sutun] = CIKMAZ;
            yigit_.pop();
            ++ist_.geriDonus;
            if (!yigit_.isEmpty()) {
                mevcut_ = yigit_.top();
                mevcut_.yon = k.tersYon();
            }
        }
        if (adimSonrasi) adimSonrasi(*this);
    }
    return false;  // tüm erişilebilir hücreler denendi, çıkış yok
}

std::string Labirent::ciz(bool renkli) const {
    static const char YON_OKU[] = {'v', '<', '^', '>'};
    std::string cikti;
    cikti.reserve(static_cast<size_t>((genislik_ + 16) * yukseklik() * (renkli ? 3 : 1)));
    const char* sonRenk = nullptr;

    auto yaz = [&](char ch, const char* renk) {
        if (renkli && renk != sonRenk) {
            cikti += renk ? renk : RENK_SIFIRLA;
            sonRenk = renk;
        }
        cikti += ch;
    };

    for (int r = 0; r < yukseklik(); ++r) {
        for (int c = 0; c < genislik_; ++c) {
            if (r == mevcut_.satir && c == mevcut_.sutun && !yigit_.isEmpty())
                yaz(YON_OKU[mevcut_.yon], RENK_FARE);
            else if (harita_[r][c] == '#')
                yaz('#', RENK_DUVAR);
            else if (r == cikis_.satir && c == cikis_.sutun)
                yaz('C', RENK_CIKIS);
            else if (durum_[r][c] == YOL)
                yaz('.', RENK_YOL);
            else if (durum_[r][c] == CIKMAZ)
                yaz('x', RENK_CIKMAZ);
            else
                yaz(' ', nullptr);
        }
        if (renkli && sonRenk) {
            cikti += RENK_SIFIRLA;
            sonRenk = nullptr;
        }
        cikti += '\n';
    }
    return cikti;
}
