CC = gcc

# -g: Hata ayıklama (debugging/gdb) yapılabilmesi için sembolleri koda ekler.
CFLAGS = -Wall -Wextra -g

# 'make' yazıldığında çalışacak varsayılan hedef
all: tarsau

# Ana programı (tarsau) obje dosyalarını birleştirerek (link) oluşturur
tarsau: main.o tarsau.o
	$(CC) $(CFLAGS) -o tarsau main.o tarsau.o

# main.c dosyasını derleyerek main.o obje dosyasını üretir
main.o: main.c tarsau.h
	$(CC) $(CFLAGS) -c main.c

# tarsau.c dosyasını derleyerek tarsau.o obje dosyasını üretir
tarsau.o: tarsau.c tarsau.h
	$(CC) $(CFLAGS) -c tarsau.c

# 'make clean' komutu verildiğinde derlenmiş dosyaları ve arşivleri temizler
clean:
	rm -f *.o tarsau *.sau