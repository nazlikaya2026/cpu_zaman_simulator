	/*
 * Algoritma ve Programlama - Grup Odevi: CPU Surec Zamanlayici Simulasyonu
 * Grup: Suveybe, Nazli
 */
#include <stdio.h>

#define MAXP 20      /* en fazla surec sayisi */
#define MAXG 500     /* Gantt'ta en fazla blok sayisi */
#define SATIR 6      /* Gantt'ta satir basina blok */

/* ---------- GLOBAL DEGISKENLER (sadece Gantt ile ilgili olanlar) ----------
 * Neden global? Uc algoritma da ayni Gantt kaydina yazar; her fonksiyona
 * 6 parametre tasimak yerine ortak "kayit defteri" olarak tutulur.
 * Risk: her algoritmadan once sifirlanmazsa bir onceki algoritmanin
 * bloklari/sayaclari yeni sonuca karisir. Bu yuzden sifirla() zorunludur.
 */
int gProc[MAXG];   /* blok sahibi: surec no (1..n), BOS icin 0 */
int gBas[MAXG];    /* blok baslangic zamani */
int gBit[MAXG];    /* blok bitis zamani */
int gSayac = 0;    /* Gantt'taki blok sayisi */
int gBaglam = 0;   /* baglam degisimi sayisi */
int gSon = 0;      /* Gantt'a eklenen son SUREC blogunun no'su (0: henuz yok) */

/* Yazan: ORTAK (Suveybe + Nazli)
 * Gantt kaydini ve baglam degisimi sayacini sifirlar. Her algoritmadan once cagrilir. */
void sifirla(void)
{
    gSayac = 0;
    gBaglam = 0;
    gSon = 0;
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Gantt'a [proc bas-bit] blogu ekler. proc==0 ise bosta blogudur.
 * Surec blogu, kendinden onceki son surec blogundan farkliysa baglam degisimini
 * 1 artirir. Ilk surec ve bosta bloklari sayilmaz. */
void gantt_ekle(int proc, int bas, int bit)
{
    gProc[gSayac] = proc;
    gBas[gSayac] = bas;
    gBit[gSayac] = bit;
    gSayac++;
    if (proc != 0) {
        if (gSon != 0 && gSon != proc)
            gBaglam++;
        gSon = proc;
    }
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Her algoritmanin Gantt'ini ekrana yazar; satir basina en fazla SATIR blok.
 * static sayac: kac algoritma calistirildigini tutar (kapsami yerel, omru program boyu). */
void gantt_yazdir(char ad[])
{
    static int calismaNo = 0;   /* scope: sadece bu fonksiyon, lifetime: program sonu */
    int i;

    calismaNo++;
    printf("\n===== %d) %s =====\nGantt:\n", calismaNo, ad);
    for (i = 0; i < gSayac; i++) {
        if (gProc[i] == 0)
            printf("[BOS %d-%d] ", gBas[i], gBit[i]);
        else
            printf("[P%d %d-%d] ", gProc[i], gBas[i], gBit[i]);
        if ((i + 1) % SATIR == 0 || i == gSayac - 1)
            printf("\n");
    }
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Bitis zamanindan donus ve bekleme surelerini hesaplar.
 * Diziler adresle gecer: donus[] ve bekleme[] cagiranin dizileri doldurulur. */
void hesapla(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[])
{
    int i;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Ortalama bekleme ve ortalama donus suresini hesaplar.
 * return tek deger dondurebildigi icin iki sonuc POINTER parametrelerle verilir. */
void ortalamalar(int n, int bekleme[], int donus[], float *ortBek, float *ortDon)
{
    int i, topB = 0, topD = 0;
    for (i = 0; i < n; i++) {
        topB += bekleme[i];
        topD += donus[i];
    }
    *ortBek = (float)topB / n;
    *ortDon = (float)topD / n;
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Sonuc tablosunu surec numarasi sirasiyla yazar. */
void tablo_yazdir(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[])
{
    int i;
    printf("\nSurec  Gelis  CPU  Bitis  Donus  Bekleme\n");
    for (i = 0; i < n; i++)
        printf("P%-5d %5d %4d %6d %6d %8d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Algoritmadan sonra hesap + tablo + ozet islerini sirayla yapar.
 * Ortalama bekleme degerini *ortBek ile cagirana verir (karsilastirma icin). */
void raporla(char ad[], int n, int gelis[], int cpu[], int bitis[], float *ortBek)
{
    int donus[MAXP], bekleme[MAXP];
    float ortDon;

    gantt_yazdir(ad);
    hesapla(n, gelis, cpu, bitis, donus, bekleme);
    tablo_yazdir(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, bekleme, donus, ortBek, &ortDon);
    printf("Ortalama bekleme: %.2f  Ortalama donus: %.2f  Baglam degisimi: %d\n",
           *ortBek, ortDon, gBaglam);
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Uc ortalama bekleme suresini yan yana yazar, en dusugu belirtir.
 * Esitlikte FCFS, SJF, RR sirasiyla ilk olan secilir (bu yuzden sadece '<' kullanilir). */
void karsilastir(float fcfsB, float sjfB, float rrB)
{
    char ad[3][5] = {"FCFS", "SJF", "RR"};
    float en = fcfsB;
    int k = 0;

    if (sjfB < en) { en = sjfB; k = 1; }
    if (rrB < en)  { en = rrB;  k = 2; }
    printf("\n===== KARSILASTIRMA (ortalama bekleme) =====\n");
    printf("FCFS: %.2f   SJF: %.2f   RR: %.2f\n", fcfsB, sjfB, rrB);
    printf("En dusuk: %s\n", ad[k]);
}

/* ---------------- ALGORITMALAR ----------------
 * Hepsi ayni sekilde calisir: Gantt'a gantt_ekle ile blok ekler,
 * her surecin bitis zamanini bitis[] dizisine yazar (dizi adresle gectigi icin
 * cagiranin dizisi degisir). Cagirmadan once sifirla() cagrilmis olmalidir. */

/* Yazan: Suveybe
 * FCFS: gelis zamanina gore (esitse numara kucuk once) kesintisiz calistirir. */
void fcfs(int n, int gelis[], int cpu[], int bitis[])
{
    /* TODO (Suveybe) */
}

/* Yazan: Suveybe
 * SJF (kesintisiz): CPU bosalinca gelmis ve bitmemis surecler arasindan CPU suresi
 * en kisa olani secer. Esitlikte once gelis, sonra numara. */
void sjf(int n, int gelis[], int cpu[], int bitis[])
{
    /* TODO (Suveybe) */
}

/* Yazan: Nazli
 * Round Robin: P1..Pn dairesel dolasilir; gelmis ve bitmemis surec en fazla
 * quantum kadar calisir. Bir turda hic surec calismadiysa bosta kurali uygulanir. */
void rr(int n, int q, int gelis[], int cpu[], int bitis[])
{
    /* TODO (Nazli) */
}

/* Yazan: ORTAK (Suveybe + Nazli)
 * Girdiyi okur: n, quantum, sonra her surec icin gelis ve cpu suresi. */
int main(void)
{
    int n, q, i;
    int gelis[MAXP], cpu[MAXP], bitis[MAXP];
    float bFcfs, bSjf, bRr;

    printf("Surec sayisi: ");
    scanf("%d", &n);
    printf("Quantum: ");
    scanf("%d", &q);
    for (i = 0; i < n; i++) {
        printf("P%d gelis ve cpu suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    sifirla();
    fcfs(n, gelis, cpu, bitis);
    raporla("FCFS", n, gelis, cpu, bitis, &bFcfs);

    sifirla();
    sjf(n, gelis, cpu, bitis);
    raporla("SJF", n, gelis, cpu, bitis, &bSjf);

    sifirla();
    rr(n, q, gelis, cpu, bitis);
    raporla("Round Robin", n, gelis, cpu, bitis, &bRr);

    karsilastir(bFcfs, bSjf, bRr);
    return 0;
}
	
	
	
	
	
	
	
	
	
	
	
	
	
	return 0;
}
