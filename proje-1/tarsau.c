#include "tarsau.h"

// Dosyanın yalnızca 1 baytlık ASCII (0-127) karakterlerden oluşup oluşmadığını kontrol eder.
bool is_text_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) return false; 

    int ch;
    while ((ch = fgetc(file)) != EOF) {
        // Proje isteri: Karakter 127'den büyükse veya NULL (0) byte ise metin dosyası değildir.
        if (ch > 127 || ch == 0) {
            fclose(file);
            return false;
        }
    }

    fclose(file);
    return true;
}

// Belirtilen metin dosyalarını tek bir .sau arşiv dosyasında birleştirir.
void archive_files(int file_count, char *files[], const char *output_file) {
    long total_size = 0;
    char org_section[ORG_SECTION_SIZE] = ""; 

    for (int i = 0; i < file_count; i++) {
        // Dosyanın metin dosyası olup olmadığını kontrol eder.
        if (!is_text_file(files[i])) {
            printf("%s giriş dosyasının formatı uyumsuzdur!\n", files[i]);
            exit(EXIT_SUCCESS); // Sorunsuz çıkış isteri
        }

        // Dosya bilgilerini (boyut, izinler) stat yapısı ile alır.
        struct stat st;
        if (stat(files[i], &st) == -1) {
            perror("Dosya bilgileri alinamadi");
            exit(EXIT_FAILURE);
        }

        // Toplam boyutun 200 MB sınırını aşıp aşmadığını denetler
        total_size += st.st_size;
        if (total_size > MAX_TOTAL_SIZE) {
            printf("Hata: Giris dosyalarinin toplam boyutu 200 MB'i gecemez.\n");
            exit(EXIT_FAILURE);
        }

        // Dosya yolundan sadece dosya adını ayırır.
        char *bname = strrchr(files[i], '/');
        bname = (bname != NULL) ? bname + 1 : files[i];

        // Organizasyon bölümü kaydını oluştur (|Dosya adı, izinler, boyut|)
        char record[512];
        sprintf(record, "%s,%o,%ld|", bname, st.st_mode & 0777, (long)st.st_size);
        strcat(org_section, record);
    }

    // Arşiv dosyasını yazma modunda (wb) oluştur
    FILE *out = fopen(output_file, "wb"); 
    if (!out) {
        perror("Cikti dosyasi olusturulamadi");
        exit(EXIT_FAILURE);
    }

    // Organizasyon string'inin uzunluğunu ilk 10 bayta 0 dolgulu olarak yazar.
    int org_len = strlen(org_section);
    fprintf(out, "%010d", org_len); 
    fprintf(out, "%s", org_section);

    // Giriş dosyalarını sırayla okuyup arşive art arda ekler.
    for (int i = 0; i < file_count; i++) {
        FILE *in = fopen(files[i], "rb");
        if (in) {
            char buffer[4096];
            size_t bytes_read;
            while ((bytes_read = fread(buffer, 1, sizeof(buffer), in)) > 0) {
                fwrite(buffer, 1, bytes_read, out);
            }
            fclose(in);
        }
    }

    fclose(out);
    printf("Dosyalar birleştirildi.\n");
}

// .sau uzantılı arşiv dosyasını okuyup içindeki dosyaları belirtilen dizine çıkarır.
void extract_archive(const char *archive_file, const char *target_dir) {
    FILE *in = fopen(archive_file, "rb");
    if (!in) {
        printf("Arşiv dosyası uygunsuz veya bozuk!\n");
        exit(EXIT_SUCCESS);
    }

    // Dosyanın başındaki ilk 10 baytı okuyarak organizasyon bölümünün boyutunu alır.
    char size_buf[11] = {0};
    if (fread(size_buf, 1, 10, in) != 10) {
        printf("Arşiv dosyası uygunsuz veya bozuk!\n");
        fclose(in);
        exit(EXIT_SUCCESS);
    }

    int org_len = atoi(size_buf);
    if (org_len <= 0) {
        printf("Arşiv dosyası uygunsuz veya bozuk!\n");
        fclose(in);
        exit(EXIT_SUCCESS);
    }

    // Organizasyon bölümünü tutmak için bellekte yer ayır ve bu bölümü okur.
    char *org_section = (char *)malloc(org_len + 1);
    if (!org_section) {
        perror("Bellek ayrilamadi");
        fclose(in);
        exit(EXIT_FAILURE);
    }

    if (fread(org_section, 1, org_len, in) != (size_t)org_len) {
        printf("Arşiv dosyası uygunsuz veya bozuk!\n");
        free(org_section);
        fclose(in);
        exit(EXIT_SUCCESS);
    }
    org_section[org_len] = '\0'; // String olarak kullanabilmek için sonlandırıcı ekle

    // Hedef dizin yoksa oluştur (0700: Kullanıcıya tam yetki)
    struct stat st = {0};
    if (stat(target_dir, &st) == -1) {
        if (mkdir(target_dir, 0700) != 0) {
            perror("Hedef dizin olusturulamadi");
            free(org_section);
            fclose(in);
            exit(EXIT_FAILURE);
        }
    }

    char extracted_names[MAX_FILES][MAX_FILENAME_LEN];
    int file_count = 0;

    // Organizasyon dizgisini parçala ve her bir dosyayı çıkarır.
    char *ptr = org_section;
    while (*ptr && file_count < MAX_FILES) {
        char filename[MAX_FILENAME_LEN] = {0};
        char perm_str[16] = {0};
        char size_str[32] = {0};

        // Virgül ve | karakterlerine göre dosya adı, izin ve boyutu ayrıştırır.
        int i = 0;
        while (*ptr != ',' && *ptr != '\0') filename[i++] = *ptr++;
        if (*ptr == ',') ptr++;

        i = 0;
        while (*ptr != ',' && *ptr != '\0') perm_str[i++] = *ptr++;
        if (*ptr == ',') ptr++;

        i = 0;
        while (*ptr != '|' && *ptr != '\0') size_str[i++] = *ptr++;
        if (*ptr == '|') ptr++;

        if (strlen(filename) == 0) break;

        long file_size = atol(size_str);
        mode_t perms = strtol(perm_str, NULL, 8); // Octal string'i sayıya çevirir.

        // Çıkarılacak dosyanın tam yolunu oluştur (Örn: d1/t1.txt)
        char full_path[512];
        snprintf(full_path, sizeof(full_path), "%s/%s", target_dir, filename);

        // Yeni dosyayı oluşturur ve arşivden 'file_size' kadar bayt kopyalar.
        FILE *out = fopen(full_path, "wb");
        if (!out) {
            perror("Dosya olusturulamadi");
            continue;
        }

        char buffer[4096];
        long bytes_left = file_size;
        while (bytes_left > 0) {
            size_t to_read = (bytes_left < (long)sizeof(buffer)) ? (size_t)bytes_left : sizeof(buffer);
            size_t bytes_read = fread(buffer, 1, to_read, in);
            if (bytes_read == 0) break; 
            fwrite(buffer, 1, bytes_read, out);
            bytes_left -= bytes_read;
        }
        fclose(out);

        // Dosyanın orijinal okuma/yazma/çalıştırma izinlerini geri yükler.
        chmod(full_path, perms);

        // Konsol çıktısı için dosya adını diziye kaydeder.
        strncpy(extracted_names[file_count], filename, MAX_FILENAME_LEN);
        file_count++;
    }

    free(org_section);
    fclose(in);

    // Proje formatına birebir uygun çıktı mesajını oluşturur.
    char final_msg[2048] = "";
    for (int i = 0; i < file_count; i++) {
        if (i > 0 && i == file_count - 1) {
            strcat(final_msg, " ve ");
        } else if (i > 0) {
            strcat(final_msg, ", ");
        }
        strcat(final_msg, extracted_names[i]);
    }

    printf("%s dizininde %s dosyaları açıldı.\n", target_dir, final_msg);
}