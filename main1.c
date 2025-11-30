#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // --- DEGISKENLER ---
    int saglik = 100;
    int enerji = 100;
    int yemek = 0;
    int siginak = 0; // 0: Yok, 1: Var
    
    int i; // FOR dongusu icin sayac degiskeni (Hata vermemesi icin buraya aldik)
    
    char komut;
    int girilenSifre; 

    // Rastgele sayi uretecini baslat
    srand(time(0));

    printf("--- HAYATTA KALMA OYUNU ---\n");
    printf("Komutlar: [A]vlan, [S]iginak, [R]est(Uyu), [F]ehlike, [P]ass(Sifre), [X]Cikis\n");

    // --- OYUN DONGUSU (DO-WHILE) ---
    do {
        printf("\nDurum -> Can: %d | Enerji: %d | Yemek: %d | Siginak: %d\n", saglik, enerji, yemek, siginak);
        printf("Komut Giriniz: ");
        scanf(" %c", &komut); 

        // --- KOMUT KONTROLU (SWITCH-CASE) ---
        switch (komut) {
            
            // AVLANMA
            case 'A': 
            case 'a':
                if (enerji < 20) {
                    printf("Enerjin yok! Once dinlenmelisin.\n");
                } else {
                    enerji = enerji - 20; 
                    
                    int sans = rand() % 100; 
                    // Sans 50'den buyukse VEYA siginak varsa
                    if (sans > 50 || siginak == 1) {
                        yemek = yemek + 1;
                        printf("Basarili! Yemek buldun.\n");
                    } else {
                        saglik = saglik - 10;
                        printf("Basarisiz! Yaralandin (-10 Can).\n");
                    }
                }
                break;

            // SIGINAK ARAMA
            case 'S':
            case 's':
                if (siginak == 1) {
                    printf("Zaten siginagin var.\n");
                } else if (enerji < 30) {
                    printf("Enerjin yetersiz.\n");
                } else {
                    enerji = enerji - 10;
                    
                    if (rand() % 100 > 50) { // %50 sans
                        siginak = 1;
                        printf("Guvenli bir yer buldun!\n");
                    } else {
                        printf("Siginak bulamadim.\n");
                    }
                }
                break;

            // DINLENME
            case 'R':
            case 'r':
                if (yemek > 0) {
                    yemek--; 
                    enerji = 100;      
                    saglik += 10;
                    if(saglik > 100) saglik = 100;
                    printf("Yemek yedin, enerji doldu.\n");
                } else {
                    enerji += 10;
                    if(enerji > 100) enerji = 100;
                    printf("Yiyecek yok. Sadece uyudun (+10 Enerji).\n");
                }
                break;

            // TEHLIKE (FOR DONGUSU)
            case 'F':
            case 'f':
                printf("!!! SALDIRI BASLADI !!!\n");
                // 3 kere arka arkaya hasar alir
                for (i = 1; i <= 3; i++) {
                    int hasar = rand() % 10; 
                    saglik = saglik - hasar;
                    printf("%d. Saldiri! %d hasar aldin.\n", i, hasar);
                }
                break;

            // SIFRELI KAPI (DO-WHILE)
            case 'P':
            case 'p':
                printf("Kilitli kapi. Sifreyi gir (Ipucu: 19).\n");
                do {
                    printf("Sifre: ");
                    scanf("%d", &girilenSifre);
                } while (girilenSifre != 19); // Dogru girene kadar sorar
                
                printf("Kapi acildi! Odul: +50 Enerji\n");
                enerji += 50;
                break;

            case 'X':
            case 'x':
                printf("Cikis yapiliyor...\n");
                break;

            default:
                printf("Gecersiz komut!\n");
        }
        
        if (saglik <= 0) {
            printf("\n--- OLDUNUZ, OYUN BITTI ---\n");
            break; 
        }

    } while (komut != 'X' && komut != 'x'); 

    return 0;
}
