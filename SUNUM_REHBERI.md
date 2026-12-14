# Replate — Kısa Sunum Rehberi

*Her lokmaya ikinci bir şans.* (Give food a second chance.)

Toplam süre: yaklaşık **10 dakika**. Senaryo tek oturumda, araya sıfırlama koymadan yapılır.

## Hazırlık (sunumdan hemen önce)

1. `data` klasöründe hiç kayıt yoksa önce `generate_data.bat` dosyasını çalıştırın
   (sunucu kapalıyken). Demo verisi yalnızca klasörde hiç kayıt yoksa oluşturulur; mevcut
   kayıtlara dokunulmaz. Sonra `start.bat` dosyasını çalıştırın; tarayıcıda
   `http://127.0.0.1:8080` açılır. `start.bat` kendiliğinden veri oluşturmaz.
2. Giriş ekranındaki **Veri Yapıları (ders bölümü)** bağlantısını açın, sağ üstteki
   **Demo Verisini Sıfırla** düğmesine basın ve onaylayın. Mevcut kayıtlar önce
   `data/backup_<zaman>_*.txt` olarak yedeklenir, sonra demo verisi *şimdiki saate göre*
   yeniden oluşturulur. Bazı senaryolar dakikalara bağlıdır (13 ve 25 dakika kalan
   bağışlar), bu yüzden sıfırlamayı sunumdan en fazla 5–10 dakika önce yapın.
3. **Panel Değiştir** ile giriş ekranına dönün. Giriş ekranında sarı bir uyarı görürseniz,
   bazı veri satırları hatalı olduğu için yüklenmemiştir; uyarı yedek dosyanın adını söyler.

## Uygulamanın yapısı

* **Giriş ekranı:** Bağışçı Paneli, Talep Sahibi Paneli ve küçük bir Veri Yapıları bağlantısı.
  Şifre ve kayıt yoktur; panel içinde sağ üstten örnek bir kurum (demo kimliği) seçilir.
  Seçilen kimlik her zaman üst çubukta görünür ve tarayıcıda hatırlanır.
* **Bağışçı Paneli:** Ana Sayfa, Bağış Ekle, Bağışlarım, Gelen Talepler, Dağıtımlarım.
* **Talep Sahibi Paneli:** Mevcut Gıdalar, Taleplerim, Teslimatlarım.
* **Veri Yapıları:** Veri yapılarının canlı içeriği, Ulaşım Ağı (graf, komşuluk matrisi,
  Dijkstra), Sistem Geneli Dağıtım ve Demo Verisini Sıfırla.
* İki panel ve Veri Yapıları bölümü aynı C++ sunucusunu ve aynı `data/` dosyalarını kullanır.
  Her sayfa değişiminde veri sunucudan yeniden okunur. Panellerde teknik terim yoktur.

## Talep akışı (kısaca)

* Talep sahibi kategori seçmez; **Mevcut Gıdalar** sayfasında bağışçıların şu anda
  paylaştığı gıdaları görür ve birine **Talep Et** der. Pencerede yalnızca porsiyon sorulur;
  kurum adı ve teslim adresi seçili kimlikten gelir.
* Süresi dolmuş veya tamamı ayrılmış gıdalar listede görünmez.
* Bekleyen bir talep, o bağıştan istediği porsiyonu **ayırır** (rezervasyon). Kartta
  "N porsiyon talep edilebilir" = bağıştaki miktar − bekleyen taleplerin ayırdığı miktar.
  Fazlası istenirse C++ sunucusu talebi reddeder. Talep iptal edilince veya karşılanamayınca
  ayrılan porsiyonlar serbest kalır. Ayrılan miktar, atanan veya teslim edilen miktarla
  karıştırılmaz: atama ancak bağışçı dağıtımı başlattığında yapılır.
* Talep alınırken C++ tarafı şunları kontrol eder: gıda hâlâ mevcut mu, miktar uygun mu,
  soğuk gıda için buzdolabı var mı, bağışçıdan talep sahibine yol var mı (Dijkstra) ve gıda
  son tüketim zamanından önce ulaşabilir mi.
* Talep edilen gıdanın süresi dolarsa talep "Gıda Artık Mevcut Değil" olarak kapanır,
  talep sahibi Mevcut Gıdalar sayfasında uyarı görür ve başka bir gıda seçebilir. Sistem
  hiçbir zaman sessizce başka bir gıda atamaz.

## Demo senaryosu (13 adım)

1. **Giriş ekranı → Bağışçı Paneli.** Sağ üstte **Anadolu Sofrası Lokantası** seçili olsun.
   Problemi anlatın: fazla gıda birkaç saat içinde israf olur.
2. **Bağış Ekle:** `Kuru Fasulye`, Hazır Yemek, normal saklama, **40 porsiyon**, son tüketim
   birkaç saat sonra. Bağışçı adı ve konum otomatik gelir. Bağış bağlı listenin sonuna ve
   son tüketim zamanına göre öncelikli kuyruğa eklenir.
3. **Panel Değiştir → Talep Sahibi Paneli**, kimlik **Umut Eli Derneği**.
4. **Mevcut Gıdalar:** Kuru Fasulye kartı görünür: bağışçı, kategori, saklama koşulu,
   kalan süre ve "40 porsiyon talep edilebilir".
5. Kartta **Talep Et** → **15** porsiyon → **Talebi Gönder**. Taleplerim sayfası açılır,
   durum "Onay Bekliyor". Mevcut Gıdalar'a dönülürse kart artık 25 porsiyon gösterir
   (15 porsiyon ayrıldı). 30 gibi fazla bir miktar denenirse sunucu reddeder.
6. **Panel Değiştir → Bağışçı Paneli** (Anadolu Sofrası).
7. **Gelen Talepler:** yalnızca bu bağışçının bağışlarına gelen talepler görünür: gıda,
   miktar, talep sahibi, talep zamanı, sıradaki yer ve durum. Bireysel talep sahibinin adı
   gizlenir. Sıra elle değiştirilemez.
8. **Dağıtımlarım → Dağıtımı Başlat:** C++ algoritması bu bağışçının bağışlarını son tüketim
   zamanı en yakından başlayarak ele alır; her bağış için yalnızca o bağışa gelen talepler
   geliş sırasına (FIFO) göre karşılanır. Sonuç: Etli Pilav → Umut Eli 15, Kuru Fasulye →
   Umut Eli 15 porsiyon.
9. Kayıttaki **Rota** düğmesi: ulaşım ağında Dijkstra ile bulunan en kısa yol yeşil çizilir
   (Anadolu Sofrası → Umut Eli Derneği, 900 m).
10. **Panel Değiştir → Talep Sahibi Paneli** (Umut Eli Derneği).
11. **Taleplerim / Teslimatlarım:** talep "Atandı · Teslimat Bekleniyor"; teslimatta bağışçı,
    porsiyon, mesafe ve rota görünür. Tamamı atanmış olsa bile teslim alınmadan
    "teslim edildi" sayılmaz.
12. **Teslim Aldım:** teslimat "Teslim Edildi", talep "Teslim Alındı" olur.
13. **Panel Değiştir → Veri Yapıları:** bağlı listede yeni bağışı (D13), öncelikli kuyrukta
    kalan 25 porsiyonla Kuru Fasulye'yi, FIFO kuyrukta bekleyen talepleri (her biri
    `→ D<numara>` ile hangi bağışa ait olduğunu gösterir) ve geçmişe taşınan tamamlanmış
    talepleri gösterin. Ardından aşağıdaki iki bölümü anlatın.

İsteğe bağlı ek gösterimler: Taleplerim'de bekleyen bir talebi **Talebi İptal Et** ile iptal
edin (ayrılan porsiyonlar serbest kalır); kimliği **Bereket Market** yapıp Gelen Talepler'de
yalnızca Bereket Market'e ait taleplerin göründüğünü gösterin; Bağışlarım'da talep bekleyen
bir bağışın düzenleme ve silme düğmelerinin kapalı olduğunu gösterin.

## Sistem Geneli Dağıtım (Veri Yapıları bölümü)

**Tüm Bağışları Dağıt** düğmesi tüm bağışçıların bağışlarını birlikte dağıtır. Sonuç
kartında akış diyagramı ve her atamanın açıklaması görünür:

| Senaryo | Ne oluyor? | Gösterdiği kavram |
|---|---|---|
| D12 Dilimlenmiş Meyve Tabağı (13 dk kaldı) | Şefkat Evi'ne teslim 14 dk sürer → talep "Karşılanamadı" | Süre kontrolü + Dijkstra mesafesi |
| D8 Susamlı Simit (25 dk kaldı) | Önce Ayşe K. (5), sonra Şefkat Evi (15) | Aynı bağışa gelen talepler FIFO sırasıyla |
| D11 Ayran (soğuk) | Umut Eli'nin buzdolabı yok → talep "Karşılanamadı" | Saklama koşulu, rota hesaplanmadan önce kontrol edilir |
| D7 Paketli Bisküvi | Kuzey Köy Dayanışma Evi'ne yol yok → talep "Karşılanamadı" | Ulaşılamayan düğüm |
| D6 Sebzeli Makarna | Süresi dolmuş, hiç dağıtılmaz, listede görünmez | Süresi dolan bağış listede kalır, kuyruktan çıkar |

Demo verisinde bazı talepler (T6, T8, T9) eski ya da değişmiş koşulları göstermek için
doğrudan dosyaya yazılmıştır; arayüzden aynı talep oluşturulmak istenseydi sunucu bunları
baştan reddederdi.

* Bağışçı panelindeki dağıtım aynı C++ fonksiyonunu kullanır; tek fark, yalnızca seçilen
  bağışçının konumundaki bağışları değerlendirmesidir (`distribute(app, location)`).
* Dağıtımda kuyruk gerçekten FIFO kullanılır: her bağış için talepler sırayla
  `dequeue` edilir; talep yalnızca `donationId` alanı bu bağışı gösteriyorsa karşılanır.
  Hâlâ ihtiyacı olan talep `enqueue` ile sona eklenir; tamamlanan veya karşılanamayan talep
  geçmişe taşınır ve ayırdığı porsiyonlar serbest kalır.
* Gıdanın son tüketim zamanı teslimattan önce geçerse kayıt "Süresi Geçti" olur, teslim
  onayı verilemez ve talep "Gıda Artık Mevcut Değil" olarak kapanır. Talep sahibi başka bir
  gıda seçebilir; sistem yerine başka gıda atamaz.
* Bu yöntemin **açgözlü (greedy)** olduğunu, basit ve açıklanabilir ama her zaman
  en iyi (optimal) sonucu vermediğini belirtin.

## Ulaşım Ağı ve Dijkstra (Veri Yapıları bölümü)

1. Anadolu Sofrası Lokantası → Şefkat Evi en kısa yolunu hesaplayın (yeşil yol).
2. Varış olarak Kuzey Köy Dayanışma Evi'ni seçin → "Ulaşılamaz" uyarısı.
3. **Yol Yönetimi** ile Altın Başak Fırını – Kuzey Köy arasına 2400 m yol ekleyin
   ve rotayı tekrar hesaplayın → artık ulaşılabilir.
4. Dijkstra'yı anlatın: `dist`, `visited`, `prev` dizileri, her adımda en yakın
   ziyaret edilmemiş düğüm, komşuluk matrisi ile **O(V²)**.
5. Veri Yapıları sekmesindeki komşuluk matrisi C++ dizisindeki sayıları aynen gösterir:
   `-1` = yol yok (NO_EDGE), köşegen de `-1`'dir.

## Veri yapılarının basit anlatımı

* **Tek yönlü bağlı liste:** Her düğüm bir bağışı ve bir sonraki düğümün adresini tutar.
  Tüm bağışlar (süresi dolanlar ve dağıtılanlar dahil) burada kalır; Bağışlarım sayfasındaki
  arama da bu listede baştan sona yürüyerek yapılır.
* **Öncelikli kuyruk:** Son tüketim zamanına göre sıralı tutulan bağlı liste. En acil bağış
  her zaman en öndedir; dağıtım bu sırayla yapılır.
* **Kuyruk (FIFO):** Talepler geliş sırasıyla bekler. Her talep belirli bir bağışa
  (`donationId`) bağlıdır. İlk gelen ilk değerlendirilir; kısmen karşılanan talep yerini korur.
  Bir bağışın ayrılmış porsiyonu, kuyruktaki o bağışa ait taleplerin kalan miktarlarının
  toplamıdır; ayrıca saklanmaz.
* **Yığın:** Bağış ekleme, düzenleme ve silme işlemlerini saklar. Son yapılan işlem ilk geri
  alınır (LIFO). Kapasite 100'dür; doluysa kullanıcı uyarılır. Bağışçı yalnızca en üstteki
  işlem kendisine aitse geri alabilir.
* **Graf:** Konumlar düğüm, yollar ağırlıklı kenardır ve komşuluk matrisinde tutulur.
  Dijkstra bu matristen en kısa teslimat rotasını bulur.

## Olası sorular

* **Giriş ve şifre neden yok?** Proje bir veri yapıları prototipidir. Demo kimliği yalnızca
  ulaşım ağındaki bir bağışçı veya talep sahibi konumudur; paneller veriyi bu konuma göre
  süzer. Gerçek bir sistemde kimlik doğrulama gerekir.
* **Neden STL kullanılmadı?** Ders amacı yapıları elle uygulamak; `vector`, `queue`,
  `map`, `sort` gibi hazır yapılar çekirdek mantıkta kullanılmadı.
* **Neden .h dosyası yok?** Her veri yapısı (sınıf tanımı ve fonksiyonları) kendi
  `.cpp` dosyasında. `main.cpp` diğer `.cpp` dosyalarını sırayla `#include` eder ve tek
  seferde derlenir; include guard'lar sayesinde hiçbir şey iki kez tanımlanmaz.
  HTTP ve JSON sadece `WebServer.cpp` içinde; veri yapıları web'den habersizdir.
* **Kuyrukta ortadan nasıl talep siliniyor?** Kuyruk bir tur döndürülür: `n` kez
  `dequeue` yapılır, silinecek talep dışındakiler `enqueue` ile geri eklenir. Sıra korunur.
* **Neden komşuluk matrisi?** Az sayıda düğüm (en fazla 30); kenar okuma O(1) ve
  kod basit. Seyrek büyük graflarda komşuluk listesi daha uygun olurdu.
* **Öncelikli kuyruk neden heap değil?** Sıralı bağlı liste daha kolay anlatılır;
  ekleme O(n), çıkarma O(1). Heap ile ekleme O(log n) olurdu.
* **Talep sahibi neden kategori seçmiyor?** Yalnızca gerçekten var olan gıda talep
  edilebilsin diye. Talep belirli bir bağışa bağlanır; böylece eşleşme açık ve
  doğrulanabilir olur, yetersiz gıda için boşuna talep birikmez.
* **İki kurum aynı gıdayı isterse?** İlk talep porsiyonları ayırır; ikinci kurum yalnızca
  kalan miktarı isteyebilir. Dağıtımda da geliş sırası (FIFO) korunur.
* **Dağıtım geri alınabilir mi?** Hayır; dağıtım yapıldığında geri alma yığını temizlenir.
* **Veriler nerede?** `data/` klasöründeki `|` ile ayrılmış metin dosyalarında;
  sunucu yeniden başlatılınca aynen yüklenir. Hatalı satırlar atlanır, sayısı bildirilir
  ve dosyaların ilk hali yedeklenir. Tek bir dosya eksikse diğer kayıtlar korunur.
