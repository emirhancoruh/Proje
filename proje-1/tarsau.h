#ifndef TARSAU_H
#define TARSAU_H

// Gerekli standart kütüphaneler ve sistem çağrıları (stat, chmod vb.) için başlık dosyalarıdır.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/types.h>

// Proje isterlerinde belirtilen limitler ve kısıtlamalar
#define MAX_FILES 32                       // Arşivlenebilecek maksimum dosya sayısı
#define MAX_TOTAL_SIZE (200 * 1024 * 1024) // Arşivlenebilecek maksimum toplam boyut (200 MB)
#define MAX_FILENAME_LEN 256               // Maksimum dosya adı uzunluğu
#define ORG_SECTION_SIZE (MAX_FILES * 512) // Organizasyon (içerik) bölümü için ayrılan maksimum bellek

// Dosyaların meta verilerini (isim, izin, boyut) tutmak için tasarlanmış yapıdır.
typedef struct {
    char filename[MAX_FILENAME_LEN];
    mode_t permissions; // Dosyanın okuma/yazma/çalıştırma izinleri (octal formatta)
    off_t size;         // Dosyanın bayt cinsinden boyutu
} FileInfo;

// Programın ana işlemlerini yürüten fonksiyonların bildirimleridir.
void archive_files(int file_count, char *files[], const char *output_file); // -b (arşivleme) işlemi
void extract_archive(const char *archive_file, const char *target_dir);     // -a (çıkarma) işlemi
bool is_text_file(const char *filename);                                    // Dosyanın sadece ASCII içerdiğini kontrol eden fonksiyon

#endif // TARSAU_H