#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <algorithm>
#include <cmath>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->resize(1000, 600);
    this->setWindowTitle("Graf Algoritmaları Simülatörü");

    // (x, y, genislik, yukseklik) seklinde konumlandiriyoruz

    algoritmaSecici = new QComboBox(this);
    algoritmaSecici->setGeometry(20, 20, 150, 30);
    algoritmaSecici->addItem("Prim Algoritmasi");
    algoritmaSecici->addItem("Kruskal Algoritmasi");
    algoritmaSecici->addItem("Dijkstra Algoritmasi");
    algoritmaSecici->addItem("Bellman-Ford Algoritmasi");

    calistirButonu = new QPushButton("Calistir", this);
    calistirButonu->setGeometry(180, 20, 100, 30);

    sifirlaButonu = new QPushButton("Sifirla", this);
    sifirlaButonu->setGeometry(290, 20, 100, 30);

    connect(calistirButonu, &QPushButton::clicked, this, &MainWindow::calistirTiklandi);
    connect(sifirlaButonu, &QPushButton::clicked, this, &MainWindow::sifirlaTiklandi);

    // Animasyon saatimizi kuruyoruz ama simdilik baslatmiyoruz
    animasyonAdimi = 0;
    zamanlayici = new QTimer(this);
    connect(zamanlayici, &QTimer::timeout, this, &MainWindow::sonrakiAnimasyonAdimi);

    //  SAG TARAFTAKI ISLEM GECMISI
    islemGecmisi = new QListWidget(this);
    islemGecmisi->setGeometry(700, 20, 230, 550);

    //7 dugumlu grafimizi cizdiriyoruz
    QMessageBox::StandardButton cevap;
    cevap = QMessageBox::question(this, "Harita Secimi",
                                  "Hazir harita kullanmak ister misiniz?\n\n"
                                  "Yes = Hazir Harita\n"
                                  "No = Kendim Cizecegim(ekrana tıklayarak)",
                                  QMessageBox::Yes | QMessageBox::No);

    if (cevap == QMessageBox::Yes) {
        grafiOlustur();
    } else {
        // Fare ile tiklayip kendi dugumlerini ekleyecek.
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::grafiOlustur() {
    nodes.clear();
    edges.clear();

    nodes.push_back(Node(0, "A", 150, 100));
    nodes.push_back(Node(1, "B", 350, 100));
    nodes.push_back(Node(2, "C", 550, 100));
    nodes.push_back(Node(3, "D", 150, 300));
    nodes.push_back(Node(4, "E", 350, 300));
    nodes.push_back(Node(5, "F", 550, 300));
    nodes.push_back(Node(6, "G", 350, 450));

    edges.push_back(Edge(0, 1, 4));  // A - B
    edges.push_back(Edge(1, 2, 6));  // B - C
    edges.push_back(Edge(0, 3, 5));  // A - D
    edges.push_back(Edge(1, 3, 10)); // B - D
    edges.push_back(Edge(1, 4, 7));  // B - E
    edges.push_back(Edge(2, 4, 3));  // C - E
    edges.push_back(Edge(3, 4, 2));  // D - E
    edges.push_back(Edge(4, 5, 8));  // E - F
    edges.push_back(Edge(2, 5, 5));  // C - F
    edges.push_back(Edge(3, 6, 4));  // D - G
    edges.push_back(Edge(4, 6, 9));  // E - G
}

void MainWindow::sifirlaTiklandi() {
    seciliDugumId=-1;
    zamanlayici->stop();
    animasyonAdimi = 0;
    secilenYollar.clear();


    for(auto& n : nodes) {
        n.visited = false;
    }
    update(); // Ekrani yenile
}

void MainWindow::calistirTiklandi() {
    sifirlaTiklandi(); // Once ekrani temizle

    if(algoritmaSecici->currentText() == "Prim Algoritmasi") {
        primCalistir();
        zamanlayici->start(1500);
    }
    else if(algoritmaSecici->currentText()=="Kruskal Algoritmasi"){
        kruskalCalistir();
        zamanlayici->start(1500);
    }

    else if (algoritmaSecici->currentIndex() == 2) {
        dijkstraCalistir();
        zamanlayici->start(1500);
    }
    else if (algoritmaSecici->currentIndex() == 3) {
        bellmanFordCalistir();
        zamanlayici->start(1500);
    }
}

void MainWindow::primCalistir() {
    if (nodes.empty()) return;
    islemGecmisi->clear();
    islemGecmisi->addItem("--- PRIM BASLADI ---");
    int toplamMaliyet = 0;
    nodes[0].visited = true; // A dugumunu secerek basla
    unsigned int ziyaretEdilenSayisi = 1;

    while(ziyaretEdilenSayisi < nodes.size()) {
        int enKisaMesafe = 999999;
        Edge enIyiYol(0, 0, 0);
        bool yolBulundu = false;

        for(Edge e : edges) {
            bool u_ziyaretEdildi = nodes[e.u].visited;
            bool v_ziyaretEdildi = nodes[e.v].visited;

            if((u_ziyaretEdildi && !v_ziyaretEdildi) || (!u_ziyaretEdildi && v_ziyaretEdildi)) {
                if(e.weight < enKisaMesafe) {
                    enKisaMesafe = e.weight;
                    enIyiYol = e;
                    yolBulundu = true;
                }
            }
        }

        if(yolBulundu) {
            secilenYollar.push_back(enIyiYol);
            toplamMaliyet += enIyiYol.weight;
            islemGecmisi->addItem(nodes[enIyiYol.u].name + " <-> " + nodes[enIyiYol.v].name + " (Maliyet: " + QString::number(enIyiYol.weight) + ")");
            nodes[enIyiYol.u].visited = true;
            nodes[enIyiYol.v].visited = true;
            ziyaretEdilenSayisi++;
        } else {
            break;
        }
    }

    // Hesaplama bittikten sonra, cizim sirasinda yesile donmeleri icin durumlari sifirliyoruz
    for(auto& n : nodes) n.visited = false;
    nodes[0].visited = true; // Sadece ilk dugum yesil baslasin

    islemGecmisi->addItem("TOPLAM AĞ MALİYETİ: " + QString::number(toplamMaliyet));
    islemGecmisi->scrollToBottom();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing); // DAIRELERIN DUZGUN OLMASI ICIN

    //  YOLLARI CIZIYORUZ
    painter.setPen(QPen(Qt::black, 2));

    for (const Edge& edge : edges) {
        Node n1 = nodes[edge.u];
        Node n2 = nodes[edge.v];

        // DAIRELERIN GENISLIGI 40 OLDUGUNDAN MERKEZE ALMAK ICIN 20 EKLERIZ
        int baslangicX = n1.x + 20;
        int baslangicY = n1.y + 20;
        int bitisX = n2.x + 20;
        int bitisY = n2.y + 20;

        painter.drawLine(baslangicX, baslangicY, bitisX, bitisY);

        // AGIRLIKLARI YAZDIRIYORUZ
        int ortaX = (baslangicX + bitisX) / 2;
        int ortaY = (baslangicY + bitisY) / 2;

        painter.setPen(Qt::red);
        QFont font = painter.font();
        font.setBold(true);
        font.setPointSize(12);
        painter.setFont(font);

        // YAZI CIZGININ UZERINE GELMESIN DIYE 5 YUKARI KAYDIRIYORUZ
        painter.drawText(ortaX, ortaY - 5, QString::number(edge.weight));

        // Kalemi eski rengine dondururuz
        painter.setPen(QPen(Qt::black, 2));
    }

    // YESIL ANIMASYON YOLLARINI CIZIYORUZ
    painter.setPen(QPen(Qt::green, 5));
    for (int i = 0; i < animasyonAdimi; i++) {
        int baslangicX = nodes[secilenYollar[i].u].x + 20;
        int baslangicY = nodes[secilenYollar[i].u].y + 20;
        int bitisX = nodes[secilenYollar[i].v].x + 20;
        int bitisY = nodes[secilenYollar[i].v].y + 20;
        painter.drawLine(baslangicX, baslangicY, bitisX, bitisY);
    }

    // DUGUMLERI CIZIYORUZ
    for (const Node& node : nodes) {

        if (node.id == seciliDugumId) {
            painter.setBrush(Qt::white);
        } else if (node.visited) {
            painter.setBrush(Qt::green);
        } else {
            painter.setBrush(Qt::yellow);
        }

        painter.setPen(QPen(Qt::black, 2));
        painter.drawEllipse(node.x, node.y, 40, 40);

        painter.setPen(Qt::black);
        painter.drawText(node.x, node.y, 40, 40, Qt::AlignCenter, node.name);
    }
}


void MainWindow::sonrakiAnimasyonAdimi() {
    // cizilecek baska yol kalmadiysa saati durdurur
    if(animasyonAdimi >= (int)secilenYollar.size()) {
        zamanlayici->stop();
        return;
    }

    // Siradaki adima gecer ve o yolun ucundaki dugumleri de ziyaret edilmis isaretler
    Edge suankiYol = secilenYollar[animasyonAdimi];
    nodes[suankiYol.u].visited = true;
    nodes[suankiYol.v].visited = true;

    animasyonAdimi++;

    update();
}


void MainWindow::kruskalCalistir() {
    if (nodes.empty()) return;
    islemGecmisi->clear();
    islemGecmisi->addItem("--- KRUSKAL BASLADI ---");
    int toplamMaliyet = 0;
    // Yollari agirliklarina gore kucukten buyuge sirala
    std::vector<Edge> siraliYollar = edges;

    std::sort(siraliYollar.begin(), siraliYollar.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight; // Agirligi kucuk olan one gelsin
    });

    // Kapali dongu olusmasini engelleyecegiz.
    std::vector<int> ebeveyn(nodes.size());
    for(int i = 0; i < (int)nodes.size(); i++) {
        ebeveyn[i] = i; // Baslangicta herkes kendi kendinin lideri/ebeveyni
    }

    auto kokBul = [&ebeveyn](int i) {
        int kok = i;
        while(kok != ebeveyn[kok]) {
            kok = ebeveyn[kok];
        }
        return kok;
    };

    // Sirali yollari gezer ve agaca ekler
    for(Edge yol : siraliYollar) {
        int kokU = kokBul(yol.u);
        int kokV = kokBul(yol.v);

        // Eger yollarin kokleri farkliysa, bu cizgi dongu olusturmaz
        if(kokU != kokV) {
            secilenYollar.push_back(yol); // listeye ekle
            toplamMaliyet += yol.weight;
            islemGecmisi->addItem(nodes[yol.u].name + " <-> " + nodes[yol.v].name + " (Maliyet: " + QString::number(yol.weight) + ")");
            ebeveyn[kokU] = kokV;         // Kumeleri birlestir
        }

        // Tum dugumler baglandiginda bitir
        if(secilenYollar.size() == nodes.size() - 1) {
            break;
        }
    }

    // Cizim sirasinda dugumlerin ayni anda degil, sirayla yesil olmasi icin hepsini yesil yapariz zamanlayici onu true'ye cevirir
    for(auto& n : nodes) n.visited = false;

    islemGecmisi->addItem("TOPLAM AĞ MALİYETİ: " + QString::number(toplamMaliyet));
    islemGecmisi->scrollToBottom();
}

// ISTENILEN DUGUMLER ARASINA YOL CIZILMESI
void MainWindow::mousePressEvent(QMouseEvent *event) {
    if(zamanlayici->isActive()) return;

    int tiklananX = event->x();
    int tiklananY = event->y();
    int uzerineTiklananDugumId = -1;

    // Farenin ucuyla herhangi bir dugumun uzerine tikladindi mi
    for(const Node& node : nodes) {
        int merkezX = node.x + 20;
        int merkezY = node.y + 20;
        double mesafe = std::sqrt(std::pow(merkezX - tiklananX, 2) + std::pow(merkezY - tiklananY, 2));

        if(mesafe <= 20) {
            uzerineTiklananDugumId = node.id;
            break;
        }
    }


    if (uzerineTiklananDugumId != -1) {
        //  Bir dugumun tam ustune tikladik
        if (seciliDugumId == -1) {
            seciliDugumId = uzerineTiklananDugumId;
        }
        else if (seciliDugumId != uzerineTiklananDugumId) {
            Node n1 = nodes[seciliDugumId];
            Node n2 = nodes[uzerineTiklananDugumId];

            double cizgiMesafesi = std::sqrt(std::pow(n1.x - n2.x, 2) + std::pow(n1.y - n2.y, 2));
            int agirlik = (int)(cizgiMesafesi / 10);
            if(agirlik == 0) agirlik = 1;

            edges.push_back(Edge(seciliDugumId, uzerineTiklananDugumId, agirlik));
            seciliDugumId = -1;
        }
    }
    else {
        //  Ekranda bombos bir yere tikladik
        char siradakiHarf = 'A' + nodes.size();
        QString yeniIsim = QString(QChar(siradakiHarf));

        nodes.push_back(Node(nodes.size(), yeniIsim, tiklananX - 20, tiklananY - 20));
        seciliDugumId = -1;
    }


    this->repaint();
    QCoreApplication::processEvents();
}


void MainWindow::dijkstraCalistir() {
    if (nodes.empty()) return; // Harita bossa islem yapma

    islemGecmisi->clear();
    islemGecmisi->addItem("--- DIJKSTRA BASLADI ---");

    int baslangicDugumu = 0;
    int bitisDugumu = nodes.size() - 1;

    // Tum dugumlerin mesafesini sonsuz , onceki dugumlerini belirsiz yapar
    std::vector<int> mesafe(nodes.size(), 999999);
    std::vector<int> onceki(nodes.size(), -1);
    std::vector<bool> ziyaretEdildi(nodes.size(), false);

    mesafe[baslangicDugumu] = 0; // Baslangic noktasinin kendisine uzakligi 0'dir


    for (int i = 0; i < (int)nodes.size(); i++) {

        //  Gidilmemis dugumler arasindan en kisa mesafeye sahip olani bulur
        int u = -1;
        for (int j = 0; j < (int)nodes.size(); j++) {
            if (!ziyaretEdildi[j] && (u == -1 || mesafe[j] < mesafe[u])) {
                u = j;
            }
        }

        // ulasilabilecek bir yer kalmadiysa islemi bitirir
        if (u == -1 || mesafe[u] == 999999) break;

        ziyaretEdildi[u] = true;
        islemGecmisi->addItem("-> " + nodes[u].name + " dugumu secildi.");

        // Komsulari kontrol eder ve daha kisa yol varsa gunceller
        for (const Edge& kenar : edges) {
            int komsu = -1;
            if (kenar.u == u) komsu = kenar.v;
            else if (kenar.v == u) komsu = kenar.u;

            if (komsu != -1 && !ziyaretEdildi[komsu]) {
                int yeniMesafe = mesafe[u] + kenar.weight;
                if (yeniMesafe < mesafe[komsu]) {
                    mesafe[komsu] = yeniMesafe;
                    onceki[komsu] = u;

                    islemGecmisi->addItem("   " + nodes[komsu].name + " icin kisa yol bulundu: " + QString::number(yeniMesafe));
                }
            }
        }
    }

    // yolu cizim icin hazirlar
    secilenYollar.clear();
    int suanki = bitisDugumu;

    //  hedefe ulasim kopuksa uyari ver
    if (mesafe[bitisDugumu] == 999999) {
        QMessageBox::warning(this, "Yol Bulunamadi", "A dugumunden " + nodes[bitisDugumu].name + " dugumune giden hicbir baglanti yok!");
        return;
    }

    // Yolu sondan basa dogru topla
    while (onceki[suanki] != -1) {
        int oncekiDugum = onceki[suanki];
        for (const Edge& kenar : edges) {
            if ((kenar.u == suanki && kenar.v == oncekiDugum) ||
                (kenar.v == suanki && kenar.u == oncekiDugum)) {
                secilenYollar.push_back(kenar);
                break;
            }
        }
        suanki = oncekiDugum;
    }

    // Cizim sirasini duzeltmek icin ters cevirir
    std::reverse(secilenYollar.begin(), secilenYollar.end());

    // Animasyon sirasinda yesil olmalari icin renkleri sifirlar
    for(auto& n : nodes) n.visited = false;

    // Guzergah metnini olusturma
    QString yolMetni = "";
    std::vector<int> rotadakiDugumler;
    int gecici = bitisDugumu;

    while(gecici != -1) {
        rotadakiDugumler.push_back(gecici);
        gecici = onceki[gecici];
    }
    std::reverse(rotadakiDugumler.begin(), rotadakiDugumler.end());

    for(int i = 0; i < (int)rotadakiDugumler.size(); i++) {
        yolMetni += nodes[rotadakiDugumler[i]].name;
        if(i != (int)rotadakiDugumler.size() - 1) yolMetni += " -> ";
    }

    QString mesaj = "Baslangic: A\nHedef: " + nodes[bitisDugumu].name +
                    "\nToplam Maliyet: " + QString::number(mesafe[bitisDugumu]) +
                    "\nGidilen Guzergah: " + yolMetni +
                    "\n\nNavigasyon ciziliyor...";
    QMessageBox::information(this, "Dijkstra Sonuclari", mesaj);

    islemGecmisi->addItem("");
    islemGecmisi->addItem("--- HEDEF BULUNDU ---");
    islemGecmisi->addItem("GUZERGAH: " + yolMetni);
    islemGecmisi->addItem("TOPLAM MALIYET: " + QString::number(mesafe[bitisDugumu]));

    // En son sonucu gormek icin listeyi otomatik en alta kaydir
    islemGecmisi->scrollToBottom();
}


void MainWindow::bellmanFordCalistir() {
    if (nodes.empty()) return;

    islemGecmisi->clear();
    islemGecmisi->addItem("--- BELLMAN-FORD BASLADI ---");

    int baslangicDugumu = 0;
    int bitisDugumu = nodes.size() - 1;

    std::vector<int> mesafe(nodes.size(), 999999);
    std::vector<int> onceki(nodes.size(), -1);
    mesafe[baslangicDugumu] = 0;

    for (int i = 1; i <= (int)nodes.size() - 1; i++) {

        bool buTurdaGuncellemeOlduMu = false;
        islemGecmisi->addItem(QString::number(i) + ". Iterasyon Basladi:");

        for (const Edge& kenar : edges) {
            // Iki yonlu baglanti oldugu icin iki yonu de kontrol etmeliyiz

            // U -> V yonu
            if (mesafe[kenar.u] != 999999 && mesafe[kenar.u] + kenar.weight < mesafe[kenar.v]) {
                mesafe[kenar.v] = mesafe[kenar.u] + kenar.weight;
                onceki[kenar.v] = kenar.u;
                buTurdaGuncellemeOlduMu = true;

                islemGecmisi->addItem("   " + nodes[kenar.v].name + " icin kisa yol bulundu: " +
                                      QString::number(mesafe[kenar.u]) + " + " +
                                      QString::number(kenar.weight) + " = " +
                                      QString::number(mesafe[kenar.v]));
            }

            // V -> U yonu
            if (mesafe[kenar.v] != 999999 && mesafe[kenar.v] + kenar.weight < mesafe[kenar.u]) {
                mesafe[kenar.u] = mesafe[kenar.v] + kenar.weight;
                onceki[kenar.u] = kenar.v;
                buTurdaGuncellemeOlduMu = true;

                islemGecmisi->addItem("   " + nodes[kenar.u].name + " icin kisa yol bulundu: " +
                                      QString::number(mesafe[kenar.v]) + " + " +
                                      QString::number(kenar.weight) + " = " +
                                      QString::number(mesafe[kenar.u]));
            }
        }

        if (!buTurdaGuncellemeOlduMu) {
            islemGecmisi->addItem("   (Degisiklik olmadi, optimum yola ulasildi)");
            break;
        }
    }

    secilenYollar.clear();
    int suanki = bitisDugumu;

    if (mesafe[bitisDugumu] == 999999) {
        QMessageBox::warning(this, "Yol Yok", "Hedefe ulasim bulunamadi!");
        return;
    }

    while (onceki[suanki] != -1) {
        int oDugum = onceki[suanki];
        for (const Edge& kenar : edges) {
            if ((kenar.u == suanki && kenar.v == oDugum) || (kenar.v == suanki && kenar.u == oDugum)) {
                secilenYollar.push_back(kenar);
                break;
            }
        }
        suanki = oDugum;
    }

    std::reverse(secilenYollar.begin(), secilenYollar.end());
    for(auto& n : nodes) n.visited = false;

    // Guzergah metnini olusturma
    QString yolMetni = "";
    std::vector<int> rotadakiDugumler;
    int gecici = bitisDugumu;

    while(gecici != -1) {
        rotadakiDugumler.push_back(gecici);
        gecici = onceki[gecici];
    }
    std::reverse(rotadakiDugumler.begin(), rotadakiDugumler.end());

    for(int i = 0; i < (int)rotadakiDugumler.size(); i++) {
        yolMetni += nodes[rotadakiDugumler[i]].name;
        if(i != (int)rotadakiDugumler.size() - 1) yolMetni += " -> ";
    }

    QString mesaj = "Baslangic: A\nHedef: " + nodes[bitisDugumu].name +
                    "\nToplam Maliyet: " + QString::number(mesafe[bitisDugumu]) +
                    "\nGidilen Guzergah: " + yolMetni +
                    "\n\nNavigasyon ciziliyor...";
    QMessageBox::information(this, "Bellman-Ford Sonuclari", mesaj);

    islemGecmisi->addItem("");
    islemGecmisi->addItem("--- HEDEF BULUNDU ---");
    islemGecmisi->addItem("GUZERGAH: " + yolMetni);
    islemGecmisi->addItem("TOPLAM MALIYET: " + QString::number(mesafe[bitisDugumu]));

    islemGecmisi->scrollToBottom();
}





