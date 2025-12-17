/*Soru 4.1: Neden AVL Kullanılmalı ?
Cevap : Ağ trafiği loglarında zaman damgaları(timestamps) genellikle sıralı(100, 101, 102...)
veya neredeyse sıralı olarak gelir.Eğer bu veriyi standart bir BST'ye eklersek,
ağaç sürekli sağa doğru büyür ve bir Bağlı Liste (Linked List) yapısına dönüşür.
Bu durumda ağacın yüksekliği N olur ve arama/ekleme maliyeti O(N) seviyesine çıkar.
AVL ağacı ise her eklemede kendini dengeleyerek yüksekliği log N seviyesinde tutar.
Bu performans farkı, yüksek hızlı ağ trafiğini işlemek için kritiktir.
*/
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct AVLNode {
    long data;
    AVLNode* left, * right;
    int height;
    AVLNode(long val) : data(val), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node) {
        if (node == nullptr) return 0;
        return node->height;
    }

    int getBalance(AVLNode* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    AVLNode* insert(AVLNode* node, long val) {
        if (node == nullptr) return new AVLNode(val);

        if (val < node->data)
            node->left = insert(node->left, val);
        else if (val > node->data)
            node->right = insert(node->right, val);
        else
            return node;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && val < node->left->data)
            return rightRotate(node);
        if (balance < -1 && val > node->right->data)
            return leftRotate(node);
        if (balance > 1 && val > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && val < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void inorder(AVLNode* node) {
        if (node != nullptr) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

public:
    AVLTree() : root(nullptr) {}
    void Insert(long val) { root = insert(root, val); }
    int GetHeight() { return getHeight(root); }
    void PrintInorder() { inorder(root); cout << endl; }
};

int main() {
    AVLTree firewallLog;

    cout << "   SORU 4: AG TRAFIGI LOGLAMA SISTEMI (AVL)      " << endl;
    long baslangicZamani = 1678001;
    int paketSayisi = 15;

    cout << "\n[1] VERI AKISI BASLIYOR..." << endl;
    cout << "Senaryo: " << paketSayisi << " adet sirali zaman damgasi (Timestamp) ekleniyor." << endl;

    for (int i = 0; i < paketSayisi; i++) {
        long timestamp = baslangicZamani + i;
        firewallLog.Insert(timestamp);
        if ((i + 1) % 5 == 0)
            cout << " " <<(i + 1) << ". paket loglandi (" << timestamp << ")" << endl;
    }

    cout << "\n[2] PERFORMANS ANALIZI (YUKSEKLIK KONTROLU):" << endl;
    int agacYuksekligi = firewallLog.GetHeight();
    cout << "Toplam Dugum (N): " << paketSayisi << endl;
    cout << "AVL Agac Yuksekligi: " << agacYuksekligi << endl;
    cout << "Normal BST olsaydi Yukseklik: " << paketSayisi << " olacakti." << endl;
    if (agacYuksekligi < paketSayisi) {
        cout << "\nSONUC: AVL basariyla calisti!" << endl;
    }
    cout << "\n[3] AGAC ICERIGI (Kucukten Buyuge Sirali Loglar):" << endl;
    firewallLog.PrintInorder();

    return 0;
}