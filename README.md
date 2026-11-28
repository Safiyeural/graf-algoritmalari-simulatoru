# Graf Algoritmaları Simülatörü (C++ / Qt Widgets)

C++17 ve Qt Framework (`QPainter`, `QTimer`, `Qt Widgets`) kullanılarak geliştirilmiş, en kısa yol ve minimum kapsayan ağaç (MST) algoritmalarının çalışma mantığını adım adım animasyonlu olarak görselleştiren masaüstü simülasyon uygulaması.

![Uygulama Ekran Görüntüsü](ekran_goruntusu.png)

## Desteklenen Algoritmalar
- **Prim Algoritması:** Başlangıç düğümünden (`A`) itibaren tüm düğümleri döngü oluşturmadan en düşük toplam maliyetle bağlayan Minimum Kapsayan Ağacı (MST) adım adım oluşturur.
- **Kruskal Algoritması:** Kenarları ağırlıklarına göre küçükten büyüğe sıralayarak ve ayrık kümeler (Union-Find) mantığıyla döngüleri engelleyerek Minimum Kapsayan Ağacı hesaplar.
- **Dijkstra Algoritması:** Başlangıç düğümünden hedef düğüme giden en kısa yolu ve toplam maliyeti adım adım hesaplayarak güzergahı çizer.
- **Bellman-Ford Algoritması:** Kenar gevşetme (edge relaxation) iterasyonlarını adım adım listeleyerek hedef düğüme ulaşan en kısa yolu bulur.

## Öne Çıkan Özellikler
- **Hazır Ağ Topolojisi veya Özel Çizim:** Uygulama açılışında hazır 7 düğümlü örnek graf ile başlanabilir ya da boş tuvale fareyle tıklayarak sıfırdan düğüm ve ağırlıklı kenarlar eklenebilir.
- **Dinamik Graf Genişletme:** Hazır harita üzerine yeni düğümler eklenebilir; iki düğüme sırayla tıklanarak aralarındaki mesafeye göre otomatik ağırlıklandırılmış yeni kenarlar çizilebilir.
- **Adım Adım Görsel Animasyon ve İşlem Geçmişi:** Seçilen kenarlar `QTimer` ile sırayla yeşile boyanırken sağ panelde her iterasyonun maliyeti ve toplam sonuç anlık olarak raporlanır.

## Gereksinimler
- **C++17** uyumlu derleyici (MinGW / GCC / MSVC)
- **Qt 5** veya **Qt 6** (`Core`, `Gui`, `Widgets` modülleri)

## Kurulum ve Çalıştırma
1. Depoyu bilgisayarınıza klonlayın:
   ```bash
   git clone https://github.com/Safiyeural/graf-algoritmalari-simulatoru.git
   cd graf-algoritmalari-simulatoru
   ```
2. `graf_simulatoru.pro` dosyasını **Qt Creator** ile açın, kit yapılandırmasını onaylayın (**Configure Project**) ve **Run** (`Ctrl + R`) ile derleyip çalıştırın.
