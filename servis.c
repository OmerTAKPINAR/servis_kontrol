#include <stdio.h>
#include<string.h>
#define plaka_uzunluk 16                                                        //maksimum plaka uzunlugu

typedef struct {
    char plaka[plaka_uzunluk];
    double koltuk;                                                              //koltuk sayisi
    double yolcu;                                                               //otobuste bulunan yolcular
}servis;
int main() {
    FILE *girdi, *iptal, *devam;
    servis otobus;
    int iptalsayac=0,devamsayac=0,plakasayac=0;                                 //plaka,iptal ve devam sayaclari
    double oran;                                                                //otobus doluluk orani
    girdi=fopen("servisler.txt","r");                                           //servisler.txt'yi acar
    if (girdi==NULL){                                               //servis dosyasi acilmazsa hata kodu geri gonderilir
        printf("hata : servisler.txt dosyasi hatali\n");                        //hata ciktisi
        return 1;
    }
    iptal= fopen("iptal.txt","w");                                              //iptal edilecek otobusler
    devam=fopen("devam.txt","w");                                               //kullanima devam edecek otobusler
    if (iptal==NULL|| devam==NULL) {                                            //cikti dosyalarini olusturamama hatasi
        printf("cikti dosyalari olusturulamiyor\n");
        return 1;
    }
    fprintf(iptal,"Iptal edilen plakalar      doluluk orani \n");
    fprintf(iptal,"---------------------------------------------\n");
    fprintf(devam,"Devam edilen plakalar         doluluk orani \n");
    fprintf(devam,"---------------------------------------------\n");
    char satir[256], fazla[2];                                                  //okunan satir ve fazladan veri kontrolu
    int satirno=0;                                                              //dosyadaki satir numarasi
    while (fgets(satir,sizeof satir,girdi)!=NULL) {                             //dosyayi satir satir okur
        satirno++;
        if (strchr(satir,'\n')==NULL && !feof(girdi)) {                        //satir diziye sigmadiysa
            int c;
            while ((c=fgetc(girdi))!='\n' && c!=EOF);                           //satirin kalanini atlar
            printf("%d. satir cok uzun, atlandi\n",satirno);
            continue;
        }
        if (sscanf(satir,"%1s",fazla)!=1) continue;                             //bos satirlari sessizce atlar
        if (sscanf(satir,"%15s %lf %lf %1s",otobus.plaka,&otobus.koltuk,&otobus.yolcu,fazla)!=3) {
            printf("%d. satir hatali, atlandi\n",satirno);                      //3'ten az veya cok veri
            continue;
        }
        plakasayac++;                                                                   //plaka sayisini sayar
        if (otobus.yolcu<0||otobus.koltuk<=0) {                                   //koltuk ve yolcu sayilarini kontrol eder
            printf("%s plakali otobusun verileri hatali \nsayima devam ediliyor\n",otobus.plaka);
            continue;
        }
        if (otobus.yolcu>otobus.koltuk) {                                        //yolcu sayisi koltuktan fazla olamaz
            printf("%s hata: yolcu sayisi koltuktan fazla girilmis\n",otobus.plaka);
            continue;
        }
        if (strlen(otobus.plaka)<7||strlen(otobus.plaka)>8) {                   //plaka karakter sayisini kontrol eder
            printf("%d. plaka hatalidir\n sayima devam ediliyor\n",plakasayac);
            continue;
        }
        oran=otobus.yolcu/otobus.koltuk;
        if (oran>=0.5) {                                                  //yolcu orani 0.5'den buyuk otobusleri ayirir
            fprintf(devam,"%-10s                    %%%.2lf\n",otobus.plaka,100*oran);//plakayi ve orani devam.txt'e yazdirir
            devamsayac++;
        } else {
            fprintf(iptal,"%-10s                    %%%.2lf\n",otobus.plaka,100*oran);//plakayi ve orani iptal.txt'e yazdirir
            iptalsayac++;
        }
    }
fprintf(iptal,"\nIptal edilen arac sayisi : %d\n",iptalsayac);                          //iptal sayaci
    fprintf(devam,"\nDevam eden arac sayisi : %d\n",devamsayac);                        //devam sayaci

    fclose(girdi);                                                              //acilan dosyalari kapatir
    fclose(iptal);
    fclose(devam);
    printf("islem tamamlandi. sonuclar iptal.txt ve devam.txt dosyalarina yazildi\n");
    return 0;
}
