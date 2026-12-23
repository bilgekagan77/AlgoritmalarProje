#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Her satırdaki IP ve site bilgisini bir arada tutan struct yapısı
typedef struct {
    char ip[16];
    char url[256];
} Kayit;
int main(void) {
    FILE *giris = fopen("gunluk.txt", "r"); // Giriş dosyasını okuma modunda aç
    FILE *cikis = fopen("tembel.txt", "w"); // Çıkış dosyasını yazma modunda aç
    if (giris == NULL || cikis == NULL) {
        printf("Dosya açılamadı!\n");
        if (giris != NULL) {
            fclose(giris);
        }
        if (cikis != NULL) {
            fclose(cikis);
        }
        return 1;
    }

    Kayit kayit1;
    Kayit *kptr = &kayit1;
    const char *kelimeler[5] = {"oyun", "game", "play", "kumar", "bahis"}; // Yasaklı kelimeler dizisi

    int toplamKayit = 0;
    int tespitSayisi = 0;

    // Dosyanın başından sonuna kadar her satırı sırayla oku
    while (fscanf(giris, "%15s %255s", kptr->ip, kptr->url) == 2) {
        toplamKayit++;

        // Orijinal URL bozulmasın diye kopyasını küçük harfe çevir
        char kucukUrl[256];
        strcpy(kucukUrl, kptr->url);
        for (char *harf = kucukUrl; *harf != '\0'; harf++) {
            *harf = (char)tolower((unsigned char)*harf);
        }

        // Yasaklı kelime kontrolü
        for (int j = 0; j < 5; j++) {
            if (strstr(kucukUrl, kelimeler[j]) != NULL) {
                fprintf(cikis, "%s\n", kptr->ip);
                printf("[TESPIT] %-15s -> %s\n", kptr->ip, kptr->url);
                tespitSayisi++;
                break;
            }
        }
    }

    printf("\nOkunan toplam kayit: %d | Tespit edilen IP sayisi: %d\n", toplamKayit, tespitSayisi);

    fclose(giris);
    fclose(cikis);
    return 0;
}