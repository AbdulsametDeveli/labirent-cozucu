#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#include "Labirent.hpp"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
static void bekle(int ms) { Sleep(static_cast<DWORD>(ms)); }
static bool konsoluHazirla() {
    // Windows konsolunda ANSI renk ve imleç kodlarını aç.
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mod = 0;
    if (h == INVALID_HANDLE_VALUE || !GetConsoleMode(h, &mod)) return false;
    return SetConsoleMode(h, mod | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
}
#else
#include <unistd.h>
static void bekle(int ms) { usleep(static_cast<useconds_t>(ms) * 1000); }
static bool konsoluHazirla() { return isatty(STDOUT_FILENO) != 0; }
#endif

namespace {

struct Ayarlar {
    std::string harita = "haritalar/harita1.txt";
    int gecikmeMs = 30;
    bool animasyon = true;
    bool renkli = true;
    bool girisVerildi = false;
    Konum giris, cikis;
};

void kullanim(const char* program) {
    std::cout
        << "Kullanim: " << program << " [harita_dosyasi] [secenekler]\n\n"
        << "Secenekler:\n"
        << "  --gecikme MS        Her adim arasinda beklenecek sure (varsayilan 30)\n"
        << "  --animasyonsuz      Sadece sonucu goster\n"
        << "  --renksiz           ANSI renklerini kapat\n"
        << "  --giris R,C         Giris hucresi (satir,sutun; 0'dan baslar)\n"
        << "  --cikis R,C         Cikis hucresi\n"
        << "  -h, --yardim        Bu mesaji goster\n\n"
        << "Giris/cikis verilmezse haritanin kenarindaki bosluklar kullanilir.\n";
}

bool konumOku(const char* metin, Konum& k) {
    int r, c;
    if (std::sscanf(metin, "%d,%d", &r, &c) != 2) return false;
    k = Konum(r, c);
    return true;
}

bool argumanlariOku(int argc, char** argv, Ayarlar& a) {
    bool girisVar = false, cikisVar = false;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        bool degerVar = i + 1 < argc;
        if (arg == "-h" || arg == "--yardim") {
            kullanim(argv[0]);
            std::exit(0);
        } else if (arg == "--gecikme" && degerVar) {
            a.gecikmeMs = std::atoi(argv[++i]);
        } else if (arg == "--animasyonsuz") {
            a.animasyon = false;
        } else if (arg == "--renksiz") {
            a.renkli = false;
        } else if (arg == "--giris" && degerVar) {
            girisVar = konumOku(argv[++i], a.giris);
            if (!girisVar) return false;
        } else if (arg == "--cikis" && degerVar) {
            cikisVar = konumOku(argv[++i], a.cikis);
            if (!cikisVar) return false;
        } else if (!arg.empty() && arg[0] != '-') {
            a.harita = arg;
        } else {
            return false;
        }
    }
    if (girisVar != cikisVar) return false;  // ikisi birlikte verilmeli
    a.girisVerildi = girisVar;
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    Ayarlar ayar;
    if (!argumanlariOku(argc, argv, ayar)) {
        kullanim(argv[0]);
        return 2;
    }

    bool terminal = konsoluHazirla();
    if (!terminal) {
        ayar.animasyon = false;  // çıktı dosyaya yönlendirildiyse animasyon anlamsız
        ayar.renkli = false;
    }

    try {
        Labirent labirent(ayar.harita);
        if (ayar.girisVerildi)
            labirent.girisCikisAyarla(ayar.giris, ayar.cikis);
        else
            labirent.girisCikisBul();

        std::function<void(const Labirent&)> ciz = nullptr;
        if (ayar.animasyon) {
            std::cout << "\x1b[2J\x1b[?25l";  // ekranı temizle, imleci gizle
            ciz = [&](const Labirent& l) {
                std::cout << "\x1b[H" << l.ciz(ayar.renkli) << std::flush;  // imleci başa al
                if (ayar.gecikmeMs > 0) bekle(ayar.gecikmeMs);
            };
        }

        bool bulundu = labirent.coz(ciz);

        if (ayar.animasyon) std::cout << "\x1b[H" << "\x1b[?25h";
        std::cout << labirent.ciz(ayar.renkli) << "\n";

        const Istatistik& ist = labirent.istatistik();
        if (bulundu)
            std::cout << "CIKIS BULUNDU!  Yol uzunlugu: " << ist.yolUzunlugu << " hucre";
        else
            std::cout << "Bu labirentin cikisi yok.";
        std::cout << "  |  Ileri adim: " << ist.adim << "  |  Geri donus: " << ist.geriDonus
                  << "\n";
        return bulundu ? 0 : 1;
    } catch (const std::exception& e) {
        if (ayar.animasyon) std::cout << "\x1b[?25h";
        std::cerr << "Hata: " << e.what() << "\n";
        return 2;
    }
}
