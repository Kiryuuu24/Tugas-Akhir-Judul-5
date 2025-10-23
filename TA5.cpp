#include <iostream>
using namespace std;

struct Node {
    int kodeBuku;
    Node* left;
    Node* right;
    Node(int val) : kodeBuku(val), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int kode) {
    if (!root) return new Node(kode);
    if (kode < root->kodeBuku) root->left = insertNode(root->left, kode);
    else if (kode > root->kodeBuku) root->right = insertNode(root->right, kode);
    return root;
}

bool searchNode(Node* root, int kode) {
    if (!root) return false;
    if (root->kodeBuku == kode) return true;
    if (kode < root->kodeBuku) return searchNode(root->left, kode);
    else return searchNode(root->right, kode);
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int kode) {
    if (!root) return nullptr;
    if (kode < root->kodeBuku) root->left = deleteNode(root->left, kode);
    else if (kode > root->kodeBuku) root->right = deleteNode(root->right, kode);
    else {
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        } else if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* succ = findMin(root->right);
            root->kodeBuku = succ->kodeBuku;
            root->right = deleteNode(root->right, succ->kodeBuku);
        }
    }
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->kodeBuku << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int pilih, kode;

    do {
        cout << "\n=== Sistem Pendataan Buku Perpustakaan ===\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Cari Buku\n";
        cout << "3. Hapus Buku\n";
        cout << "4. Lihat Semua Buku (Inorder)\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "Masukkan kode buku baru: ";
                cin >> kode;
                root = insertNode(root, kode);
                cout << "Buku berhasil ditambahkan ke sistem.\n";
                break;
            case 2:
                cout << "Masukkan kode buku yang dicari: ";
                cin >> kode;
                if (searchNode(root, kode))
                    cout << "Buku ditemukan di dalam sistem.\n";
                else
                    cout << "Buku tidak ditemukan.\n";
                break;
            case 3:
                cout << "Masukkan kode buku yang akan dihapus: ";
                cin >> kode;
                root = deleteNode(root, kode);
                cout << "Data buku telah dihapus (jika ada).\n";
                break;
            case 4:
                cout << "Daftar kode buku (urut): ";
                inorder(root);
                cout << endl;
                break;
            case 5:
                cout << "Keluar dari program.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 5);

    return 0;
}
