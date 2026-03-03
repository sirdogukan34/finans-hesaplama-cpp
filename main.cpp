#include <iostream>
#include <sqlite3.h>
#include <string>
#include <windows.h>
#include <vector>
using namespace std;
sqlite3* kur;
sqlite3_stmt* listele;
int verileri_listele()
{
    sqlite3_finalize(listele);
    if (sqlite3_open("kur.db", &kur) != SQLITE_OK)
    {
        cerr << "Dosya acilamadi!" << endl;
        return -1;
    }
    //veritabaný baðlantý cümlesi bitiþ

    string selectSQL = "SELECT * FROM finans ORDER BY id DESC LIMIT 5;";


    if (sqlite3_prepare_v2(kur, selectSQL.c_str(), -1, &listele, NULL) != SQLITE_OK)
    {
        cerr << "Sorgu hazirlanamadi: " << sqlite3_errmsg(kur) << endl;

        sqlite3_finalize(listele);
        sqlite3_close(kur);
        return -1;
    }
    else
    {

        while (sqlite3_step(listele) == SQLITE_ROW)
        {
            int veri_id=sqlite3_column_int(listele, 0);
            int veri_tl=sqlite3_column_int(listele, 1);
            int veri_dolar=sqlite3_column_int(listele, 2);
            int veri_euro=sqlite3_column_int(listele, 3);
            cout<<veri_id<<"\t"<<veri_tl<<"\t"<<veri_dolar<<"\t"<<veri_euro<<"\n";
        }
    }
    return 0;
}
void verileri_sil(int* veri)//*veri=gelen_p
{

    char *hata;
    string sql_delete= "DELETE FROM finans WHERE id="+to_string(*veri)+";";
    int silme_ok = sqlite3_exec(kur, sql_delete.c_str(), NULL, 0, &hata);

    if (silme_ok != SQLITE_OK)
    {
        cerr << "Silme Hatasi: " << hata << endl;
        sqlite3_free(hata);
    }
    else
    {
        cout << "Veri basariyla silindi!" <<endl;
    }
}

void kaydetme(float* tl_deger)
{

    string dolar,euro;
    dolar=to_string((*tl_deger)/50);
    euro=to_string((*tl_deger)/60);
    char *hata;
    string sql_kaydetme= "INSERT INTO finans(tl,dolar,euro) VALUES("+to_string(*tl_deger)+","+dolar+","+euro+");";
    int kaydetme_ok = sqlite3_exec(kur, sql_kaydetme.c_str(), NULL, 0, &hata);
    if (kaydetme_ok != SQLITE_OK)
    {
        cerr << "Kaydetme Hatasi: " << hata << endl;
        sqlite3_free(hata);
    }
    else
    {
        cout << "Veri basariyla kaydedildi!" <<endl;
    }
}

void guncelleme(float* tl_deger,int* id_numarasi)
{
    char *hata;

    string dolar,euro;
    dolar=to_string((*tl_deger)/50);
    euro=to_string((*tl_deger)/60);

    std::string sql_update = "UPDATE finans SET tl="+to_string(*tl_deger)+", dolar="+dolar+",euro="+euro+" WHERE id="+to_string(*id_numarasi)+";";
    int update_ok = sqlite3_exec(kur, sql_update.c_str(), NULL, 0, &hata);

    if (update_ok != SQLITE_OK)
    {
        std::cerr << "Güncelleme Hatasi: " << hata << std::endl;
        sqlite3_free(hata);
    }
    else
    {
        std::cout << "Veri basariyla guncelleme!" << std::endl;
    }
}
int main()
{
    float gelen;
    float* gelen_p=&gelen;
    int id;
    int* id_p=&id;

    verileri_listele();
    cout<<"guncellemek istedðiniz verinin id no giriniz:";
    cin>>(*id_p);

    cout<<"Tl:";
    cin>>(*gelen_p);
    guncelleme(gelen_p,id_p);
    verileri_listele();
    sqlite3_finalize(listele);
    sqlite3_close(kur);
    return 0;
}
