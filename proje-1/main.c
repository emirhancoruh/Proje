#include "tarsau.h"

// Programın hatalı kullanımında ekrana bilgi basan yardımcı fonksiyondur.
void print_usage() {
    printf("Kullanım:\n");
    printf("  Arşivleme: tarsau -b dosya1 dosya2 ... -o arsiv.sau\n");
    printf("  Çıkarma:   tarsau -a arsiv.sau [hedef_dizin]\n");
}

int main(int argc, char *argv[]) {
    // Yetersiz argüman kontrolü
    if (argc < 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    // ARŞİVLEME İŞLEMİ (-b)
    if (strcmp(argv[1], "-b") == 0) {
        char *input_files[MAX_FILES];
        int file_count = 0;
        char *output_file = "a.sau"; // Kullanıcı -o ile belirtmezse varsayılan arşiv adı

        // Girdi dosyalarını ve varsa -o parametresini ayrıştırır
        for (int i = 2; i < argc; i++) {
            if (strcmp(argv[i], "-o") == 0) {
                if (i + 1 < argc) {
                    output_file = argv[i + 1];
                    break; // Çıktı dosyasını aldı, ayrıştırmayı bitirir.
                } else {
                    printf("Hata: -o parametresinden sonra dosya adi belirtilmelidir.\n");
                    return EXIT_FAILURE;
                }
            } else {
                if (file_count < MAX_FILES) {
                    input_files[file_count++] = argv[i];
                } else {
                    printf("Hata: En fazla %d dosya girebilirsiniz.\n", MAX_FILES);
                    return EXIT_FAILURE;
                }
            }
        }

        if (file_count == 0) {
            printf("Hata: Arşivlenecek dosya belirtilmedi.\n");
            return EXIT_FAILURE;
        }

        // Tüm kontroller geçildiyse arşivleme fonksiyonunu tetikler.
        archive_files(file_count, input_files, output_file);

    // ARŞİVDEN ÇIKARMA İŞLEMİ (-a)
    } else if (strcmp(argv[1], "-a") == 0) {
        
        // -a argümanı en fazla 2 parametre alabilir (arşiv_adi ve opsiyonel hedef_dizin)
        if (argc < 3 || argc > 4) {
            printf("Hata: -a parametresi en fazla 2 parametre alabilir.\n");
            return EXIT_FAILURE;
        }

        const char *archive_file = argv[2];
        
        // Girilen arşiv dosyasının uzantısının .sau olup olmadığını denetler.
        int len = strlen(archive_file);
        if (len < 4 || strcmp(archive_file + len - 4, ".sau") != 0) {
            printf("Arşiv dosyası uygunsuz veya bozuk!\n");
            return EXIT_SUCCESS; 
        }

        // İkinci parametre olarak dizin girilmediyse, dosyaları geçerli dizine (".") çıkar.
        const char *target_dir = (argc == 4) ? argv[3] : "."; 

        // Çıkarma fonksiyonunu tetikle
        extract_archive(archive_file, target_dir);

    } else {
        // -a veya -b dışında geçersiz bir komut girilir ise kullanıcıya hata mesajı gösterir.
        printf("Hata: Gecersiz parametre: %s\n", argv[1]);
        print_usage();
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}