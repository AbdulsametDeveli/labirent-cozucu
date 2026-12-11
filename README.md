# Labirent Çözücü

Bir "fare"nin metin dosyasından okunan labirentte çıkışı bulmasını terminalde
adım adım canlandıran C++ programı. Çözüm, bağlı liste ile yazılmış kendi
**yığıt (stack)** sınıfımızla yapılan **geri izlemeli derinlik öncelikli arama**dır.

```
#.###################
#.  #       #.......#
#.# # ##### #.#####.#
#.#   #...# #.....#.#
#.#####.#.# #####.#.#
#.......#.  #.....#.#
#########.###.#####.#
#xxxxxxx#.....#.....#
#x#####x#######.#####
#xxxxx#xxxxxxxx.....>
#####################

CIKIS BULUNDU!  Yol uzunlugu: 61 hucre  |  Ileri adim: 82  |  Geri donus: 22
```

`.` bulunan yol, `x` denenip geri dönülen çıkmaz sokaklar, `v < ^ >` farenin
yönüdür. Terminalde renkli ve animasyonlu çalışır.

## Nasıl çalışır?

1. Harita dosyası okunur: `#` duvar, diğer karakterler boş hücredir.
2. Haritanın dış kenarındaki ilk boşluk **giriş**, son boşluk **çıkış** olur
   (istenirse `--giris` / `--cikis` ile elle verilir).
3. Fare her adımda sırasıyla **düz**, **sağa** ve **sola** gitmeyi dener.
   Gidebildiği ilk boş hücreye ilerler ve o hücreyi yığıta ekler (`push`).
4. Hiçbir yöne gidemezse bulunduğu hücreyi çıkmaz olarak işaretler,
   yığıttan çıkarır (`pop`) ve bir önceki hücreye geri döner.
5. Çıkışa ulaşıldığında yığıtta kalan hücreler girişten çıkışa giden yoldur.
   Yığıt boşalırsa labirentin çıkışı yoktur.

Her hücreye en fazla bir kez girildiği için algoritma `O(satır × sütun)`
adımda biter ve çıkışı olmayan labirentlerde de sonsuz döngüye girmez.

## Derleme ve çalıştırma

C++11 destekleyen bir derleyici (g++ veya clang++) ve `make` yeterlidir.

```bash
make                                    # Windows (MinGW): mingw32-make
./build/labirent                        # varsayılan: haritalar/harita1.txt
./build/labirent haritalar/harita2.txt --gecikme 15
./build/labirent haritalar/cikissiz.txt --animasyonsuz
```

| Seçenek | Açıklama |
|---|---|
| `--gecikme MS` | Adımlar arası bekleme (varsayılan 30 ms) |
| `--animasyonsuz` | Animasyonu atla, sadece sonucu yaz |
| `--renksiz` | ANSI renklerini kapat |
| `--giris R,C` `--cikis R,C` | Giriş ve çıkışı elle ver (satır,sütun; 0'dan başlar) |

Program çıkış bulunursa `0`, çıkış yoksa `1`, hata olursa `2` ile biter.

## Kendi haritanı ekle

`haritalar/` klasörüne herhangi bir boyutta metin dosyası koyman yeterli.
Duvarlar `#`, yollar boşluk olmalı ve dış kenarda en az iki boşluk
(giriş ve çıkış) bulunmalı.

## Proje yapısı

```
include/
  Stack.hpp      bağlı liste tabanlı şablon yığıt
  Konum.hpp      hücre konumu ve yön (aşağı / sol / yukarı / sağ)
  Labirent.hpp   harita, çözüm algoritması ve çizim
src/
  Konum.cpp
  Labirent.cpp
  main.cpp       komut satırı, animasyon
haritalar/       örnek labirentler (biri çıkışsız)
```

## Geliştirenler

[Abdulsamet Develi](https://github.com/AbdulsametDeveli) ve
[Ramazan Acar](https://github.com/rmzncr). İlk sürüm bir ders projesi olarak yazıldı.
Birlikte yaptığımız diğer proje: [raylib ile Tetris](https://github.com/rmzncr/NETAP_Tetris_Game).
Sonradan şu iyileştirmeler yapıldı: Windows'a bağımlılık kaldırıldı, harita
boyutu ve giriş/çıkış otomatik bulunuyor, harita dışına taşma ve çıkışsız
labirentte sonsuz döngü hataları giderildi, animasyon titremesiz hale getirildi.
