#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <QPaintEvent>
#include <vector>
#include <QTimer>
#include <QPushButton>
#include <QComboBox>
#include <QMouseEvent>
#include <QMessageBox>
#include <QListWidget>


struct Node{
    int id;
    QString name;
    int x,y;
    bool visited;

    Node (int id, QString name, int x, int y):id(id), name(name),x(x),y(y),visited(false){}
};

struct Edge{
    int u;
    int v;
    int weight;
    bool isMST;

    Edge (int u, int v, int w):u(u),v(v),weight(w),isMST(false){}
};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void sonrakiAnimasyonAdimi();
    void calistirTiklandi();
    void sifirlaTiklandi();


private:
    Ui::MainWindow *ui;
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::vector<Edge> secilenYollar;
    int animasyonAdimi;
    int seciliDugumId=-1;
    QTimer *zamanlayici;

    QComboBox *algoritmaSecici;
    QPushButton *calistirButonu;
    QPushButton *sifirlaButonu;
    QListWidget *islemGecmisi;

    void grafiOlustur();
    void primCalistir();
    void kruskalCalistir();
    void dijkstraCalistir();
    void bellmanFordCalistir();


};
#endif // MAINWINDOW_H
