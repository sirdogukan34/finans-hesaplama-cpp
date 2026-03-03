# 💰 Finance Console App (C++ & SQLite)

Basit ama işlevsel bir **C++ finans takip uygulaması**.  
SQLite veritabanı kullanarak TL değerini kaydeder, otomatik olarak dolar ve euro karşılığını hesaplar ve verileri günceller.

---

## 🚀 Proje Amacı

Bu uygulama:

- 📂 SQLite veritabanına bağlanır (`kur.db`)
- 📊 `finans` tablosundaki son 5 kaydı listeler
- ✏️ Seçilen ID'ye ait kaydı günceller
- 💵 Girilen TL değerinden otomatik dolar & euro hesaplar
- 🗑️ Veri silme fonksiyonu içerir (isteğe bağlı kullanım)

---

## 🛠️ Kullanılan Teknolojiler

- **C++**
- **SQLite3 (embedded database)**
- Windows Console
- SQL (INSERT, UPDATE, DELETE, SELECT)

---

## 📌 Uygulama Akışı

1. Program başlar  
2. Son 5 finans kaydı listelenir  
3. Kullanıcı güncellemek istediği ID'yi girer  
4. Yeni TL değeri girilir  
5. Dolar ve Euro otomatik hesaplanır:
   - 💵 Dolar = TL / 50  
   - 💶 Euro = TL / 60  
6. Veri güncellenir  
7. Güncel tablo tekrar listelenir  

---

## 🗃️ Veritabanı Yapısı

Tablo: `finans`

| id | tl | dolar | euro |
|----|----|-------|------|

---

## 🧠 Fonksiyonlar

### 🔹 `verileri_listele()`
Son 5 kaydı ID’ye göre azalan şekilde listeler.

### 🔹 `kaydetme()`
Yeni TL değeri ekler ve döviz karşılığını hesaplar.

### 🔹 `guncelleme()`
Seçilen ID'nin TL, dolar ve euro değerlerini günceller.

### 🔹 `verileri_sil()`
Belirtilen ID’ye ait kaydı siler.

---

## ⚠️ Teknik Notlar

- SQL sorguları string birleştirme yöntemiyle oluşturulmuştur.
- Prepared statement kullanımı güvenliği artırabilir.
- Döviz hesaplama oranları sabittir (gerçek zamanlı API yoktur).
- Pointer kullanımı eğitim amaçlıdır.
