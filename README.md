
#Proje

'main.c': Programın ana akışını kontrol eden ve kullanıcı etkileşimini sağlayan ana kaynak dosyasıdır.
'tarsau.c': Projenin çekirdek algoritmalarının, fonksiyonlarının ve arka plan işlemlerinin uygulandığı dosyadır.
`tarsau.h`: `tarsau.c` içerisinde yer alan fonksiyonların prototiplerini ve gerekli veri yapılarını barındıran başlık dosyasıdır.
`makefile`: Projenin hızlı ve hatasız bir şekilde derlenmesini sağlayan otomasyon dosyasıdır.
`rapor-1.pdf`: Projenin geliştirilme aşamalarını, kullanılan algoritmaların analizini ve teknik detayları içeren proje raporudur.

Geliştirme ve Yapım Sürecimiz
Sakarya Üniversitesi Bilgisayar Mühendisliği Sistem Programlama dersi kapsamında, takım arkadaşım Berke Gürbüz ile birlikte geliştirdiğimiz bu projede, temel amacımız Linux ortamında metin dosyalarını sıkıştırmadan tek bir dosyada birleştiren ve gerektiğinde orijinal izinleriyle dışa aktarabilen "tarsau" adında bir komut satırı aracı tasarlamaktı. Başından sonuna kadar düşük seviyeli sistem çağrılarıyla ve bellek yönetimiyle iç içe olduğumuz bu projenin geliştirme sürecini adım adım şu şekilde yürüttük:  
1. Çalışma Ortamının Hazırlanması ve Planlama
Sürece öncelikle ortamımızı standartlaştırarak başladık. Geliştirmeleri Oracle VirtualBox üzerinde koşturduğumuz bir Linux sanal makinesinde, C dili ile gerçekleştirdik. Kod tabanını temiz ve modüler tutmak adına main.c, tarsau.c ve tarsau.h dosyalarından oluşan bir mimari kurduk. Derleme işlemlerini otomatize etmek için de özel bir Makefile yapılandırdık. Hata ayıklama işlemlerinde zaman kazanmak adına derleme aşamasına -g bayrağını da ekleyerek süreci daha kontrol edilebilir kıldık.  
2. Mimari Tasarım ve Arşivlemeİşleminin Kodlanması
Uygulamanın ana gövdesi olan arşivleme tarafında, sistemin hatasız çalışması için katı denetim mekanizmaları oluşturduk:
-Format ve Kapasite Kontrolü: Eklenen dosyaların gerçekten metin dosyası olup olmadığını denetlemek için is_text_file adında bir fonksiyon yazdık. Bu fonksiyon dosyayı byte düzeyinde tarayarak, 127'den büyük ASCII değerleri veya NULL (0) karakteri içerip içermediğini kontrol ediyor. Ayrıca bellek taşmalarını önlemek için stat sistem çağrısı ile dosyaların boyutlarını hesaplayarak maksimum 32 dosya ve toplam 200 MB sınırını aşmadığımızı doğruladık.  
-Meta Veri Organizasyonu: Dosyaları birleştirirken daha sonra hatasız çıkarabilmek için bir meta veri yapısı kurduk. Dosya adı, okuma/yazma izinleri ve boyutunu aralarında virgül ,, dosyalar arasında ise | karakteri olacak şekilde bir string haline getirdik. Bu kritik bilgiyi, .sau uzantılı arşiv dosyamızın ilk 10 baytına sıfır dolgulu olarak yazarak kendi arşivleme formatımızı oluşturduk.  
3. Arşivden Çıkarma (-a) ve İzinlerin Geri Yüklenmesi
Dosyaları dışa aktarma süreci, C dilinde bellek yönetimini en yoğun kullandığımız yer oldu:
-Dinamik Bellek Yönetimi: Çıkarma işlemi başladığında, arşivin ilk 10 baytını okuyarak header boyutunu tespit ettik ve malloc ile sisteme yük bindirmeden sadece ihtiyacımız olan kadar bellek ayırdık. Eğer kullanıcı bir hedef dizin girmişse ve bu dizin yoksa, mkdir çağrısıyla bu dizini hemen oluşturduk.  
-Orijinal İzinlerin Korunması: Projenin en önemli isterlerinden biri dosyaların yetkilerini korumaktı. Dosyaları diske yazdıktan sonra, meta veriden okuduğumuz bilgileri kullanarak chmod sistem çağrısıyla dosyaların arşivlenmeden önceki orijinal erişim izinlerini birebir geri yükledik.  
4. Kapsamlı Sistem Testleri ve Güvenlik Denetimi
Yazdığımız algoritmaların kararlılığını ölçmek için uç durum testleri gerçekleştirdik:
-Konsoldan çeşitli .txt ve .dat dosyaları oluşturarak standart arşivleme ve çıkarma testlerini başarıyla tamamladık.  
-Sistemi kandırmak için dd komutuyla rastgele baytlardan oluşan sahte bir binary dosya oluşturup arşive eklemeyi denediğimizde, kurduğumuz ASCII kontrol mekanizması uyumsuzluğu anında tespit edip program çökmeden işlemi reddetti.  
-Benzer şekilde 32 dosya sınırını aşacak girişler vererek ya da eksik parametre (-o yazıp dosya adı vermeme vb.) girerek programı zorladığımızda, yazdığımız argüman yöneticisi sayesinde güvenli çıkış mesajları alabildik. chmod 400 ile sadece okunabilir yaptığımız gizli bir dosyanın arşivden yine aynı kısıtlı izinlerle çıktığını doğrulamak projenin amacına ulaştığının en iyi kanıtıydı.  
Sonuç
Bu proje sayesinde Linux tabanlı sistemlerde dosya sistemi hiyerarşisi, byte düzeyinde I/O operasyonları ve POSIX sistem çağrılarının (stat, chmod, mkdir vb.) doğrudan kullanımı konularında teorik bilgileri pratiğe dökme şansı bulduk. Bellek sızıntılarını önlemek için dinamik ayrılan alanların free() ile serbest bırakılması ve dosya işaretçilerinin güvenle kapatılması gibi sistem programlamanın temel disiplinlerini başarıyla uygulayarak projeyi sonlandırdık.
