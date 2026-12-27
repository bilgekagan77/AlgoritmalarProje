#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Her satırdaki IP ve site bilgisini tutan struct
typedef struct {
    char ip[16];
    char url[256];
} Kayit;

void kucukHarfeCevir(const char *kaynak, char *hedef);
int yasakliMi(const char *url, const char *kelimeler[], int kelimeSayisi);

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
    const char *kelimeler[5] = {"oyun", "game", "play", "kumar", "bahis"}; //Yasaklı kelimeler dizisi

    int toplamKayit = 0;
    int tespitSayisi = 0;
    
    while (fscanf(giris, "%15s %255s", kptr->ip, kptr->url) == 2) {
        toplamKayit++;
        int sonuc = yasakliMi(kptr->url, kelimeler, 5);
        if (sonuc == 1) {
            fprintf(cikis, "%s\n", kptr->ip);
            printf("[TESPİT] %-15s -> %s\n", kptr->ip, kptr->url);
            tespitSayisi++;
        }
    }

    printf("\nOkunan toplam kayıt: %d | Tespit edilen IP sayısı: %d\n", toplamKayit, tespitSayisi);

    fclose(giris);
    fclose(cikis);
    return 0;
}

// kaynak metnini bozmadan küçük harfli kopyasını hedefe yazar
void kucukHarfeCevir(const char *kaynak, char *hedef) {
    int i = 0;
    while (kaynak[i] != '\0') {
        hedef[i] = (char)tolower((unsigned char)kaynak[i]);
        i++;
    }
    hedef[i] = '\0';
}

// URL içinde yasaklı kelimelerden biri varsa 1, yoksa 0 döndürür
int yasakliMi(const char *url, const char *kelimeler[], int kelimeSayisi) {
    char kucukUrl[256];
    kucukHarfeCevir(url, kucukUrl);

    for (int j = 0; j < kelimeSayisi; j++) {
        if (strstr(kucukUrl, kelimeler[j]) != NULL) {
            return 1;
        }
    }
    return 0;
}
