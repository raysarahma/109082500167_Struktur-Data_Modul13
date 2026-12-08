# <h1 align="center"> Laporan Praktikum Modul 13 - MULTI LINKED LIST </h1>

<p align="center"> Raysa Rahma Irahim - 109082500167 </p>

## Dasar Teori
### A. Multi Linked List<br/>
Multi Linked List adalah sekumpulan list yang berbeda tetapi saling berhubungan satu sama lain. Tiap elemennya bisa membentuk list sendiri, dan biasanya ada yang berperan sebagai list induk dan list anak [1]. Contohnya list pegawai sebagai induk, lalu tiap pegawai punya list anaknya masing-masing [1]. Secara umum, node pada multi linked list bisa punya lebih dari satu pointer ke node lain [2].

### B. Operasi pada Multi Linked List<br/>
### 1. Insert<br/>
Insert induk konsepnya sama dengan insert pada Singly, Doubly, atau Circular Linked List. Kalau insert anak, elemen induknya harus diketahui dulu, baru anaknya dimasukkan ke list anak milik induk tersebut [1].
### 2. Delete<br/>
Delete anak juga harus tahu induknya dulu. Sedangkan kalau yang dihapus elemen induk, semua anak milik induk itu harus ikut dihapus [1].

### C. Circular Linked List<br/>
Circular Linked List adalah linked list yang node terakhirnya terhubung lagi ke node pertama sehingga membentuk lingkaran, jadi tidak ada NULL di ujungnya [3]. Ada dua jenis, yaitu circular singly linked list dan circular doubly linked list [3].
### 1. Traversal<br/>
Karena tidak ada NULL di akhir list, penelusuran tidak bisa berhenti dengan syarat pointer bernilai Nil. Penelusuran dimulai dari first dan berhenti ketika pointer sudah kembali ke first, biasanya ditulis dengan perulangan do-while.

## Guided
### GUIDE 01
### mll.h
```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

//operasi hapus list
void hapusListinduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```
### mll.cpp
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```
### main.cpp
```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```
Penjelasan Guide 1 : Di guided ini dibuat Multi Linked List dengan studi kasus menu restoran. List induknya berisi kategori makanan (ID dan nama kategori), sedangkan list anaknya berisi menu (ID, nama, dan harga). Dua-duanya pakai doubly linked list, jadi tiap node punya pointer next dan prev, dan list-nya punya first dan last. Yang bikin keduanya nyambung itu atribut L_Anak di node induk, jadi tiap kategori punya daftar menunya sendiri.

Di mll.h ada deklarasi struct dan semua fungsinya, mulai dari cek list kosong, bikin list, alokasi dan dealokasi, insert, delete, cari data berdasarkan ID, update data, sampai nampilin isi list dan hapus list. Operasi induk dan anak dipisah. Kalau mau nambah menu, kita harus tahu dulu mau dimasukin ke kategori mana, makanya di main yang dikirim itu misalnya Kat1->L_Anak.

Di main.cpp, pertama list induk dibuat kosong, terus dimasukin tiga kategori: K01 Makanan Berat pakai insertFirst, K02 Minuman pakai insertAfter setelah K01, dan K03 Dessert pakai insertLast. Habis itu tiap kategori diisi menu. K01 isinya M01 dan M02, K02 isinya D02 dan D01 (D02 ada di depan karena dimasukin pakai insertFirst), dan K03 isinya S01.

Setelah ditampilin, dicoba pencarian K02, M01, dan X99. X99 sengaja dipakai buat ngetes kalau datanya nggak ada. Terus ada update, nama kategori K03 diganti dari Dessert jadi Makanan Penutup, dan menu M01 diganti jadi Nasgor Gila dengan harga 28000.

Terakhir dicoba hapus. D02 dihapus pakai deleteFirstChild karena posisinya paling depan di kategori Minuman, lalu K03 dihapus pakai deleteLastParent. Menu di dalam K03 juga harusnya ikut kehapus. Jadi di akhir yang tersisa K01 (Nasgor Gila dan Ayam Bakar Madu) sama K02 (Es Teh Manis).

## UNGUIDED
### Unguided 1
### 1. Perhatikan program multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.

### multilist.h
```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

// cek list kosong
boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

// buat list kosong
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

// manajemen memori
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

// pencarian
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

// penambahan
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

// penghapusan
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

// proses semua elemen
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

// proses terhadap list
void delAll(listinduk &L);

#endif
```
### multilist.cpp
```C++
#include "multilist.h"

boolean ListEmpty(listinduk L) {
    return L.first == Nil;
}

boolean ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;
    Q->info = P;
    CreateListAnak(Q->lanak);
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

// semua anak milik induk ikut dihapus
void dealokasi(address P) {
    address_anak A;
    while (!ListEmptyAnak(P->lanak)) {
        delFirstAnak(P->lanak, A);
        dealokasiAnak(A);
    }
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil && P->info != X) {
        P = P->next;
    }
    return P;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil && P->info != X) {
        P = P->next;
    }
    return P;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil && Q != P) {
        Q = Q->next;
    }
    return Q != Nil;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil && Q != P) {
        Q = Q->next;
    }
    return Q != Nil;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (P == Nil || P == Lanak.first || P->info != X) {
        return Nil;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    P->prev = Nil;
    P->next = L.first;
    if (ListEmpty(L)) {
        L.last = P;
    } else {
        L.first->prev = P;
    }
    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec == Nil) {
        cout << "Prec tidak ada" << endl;
        return;
    }
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec == L.last) {
        L.last = P;
    } else {
        Prec->next->prev = P;
    }
    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) {
        insertFirst(L, P);
    } else {
        insertAfter(L, P, L.last);
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    P->prev = Nil;
    P->next = L.first;
    if (ListEmptyAnak(L)) {
        L.last = P;
    } else {
        L.first->prev = P;
    }
    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (Prec == Nil) {
        cout << "Prec tidak ada" << endl;
        return;
    }
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec == L.last) {
        L.last = P;
    } else {
        Prec->next->prev = P;
    }
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        insertFirstAnak(L, P);
    } else {
        insertAfterAnak(L, P, L.last);
    }
}

void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (P == Nil) {
        return;
    }
    if (L.first == L.last) {
        CreateList(L);
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (P == Nil) {
        return;
    }
    if (L.first == L.last) {
        CreateList(L);
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) {
        return;
    }
    P = Prec->next;
    if (P == L.last) {
        delLast(L, P);
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) {
        cout << "Induk " << X << " tidak ditemukan" << endl;
        return;
    }
    if (P == L.first) {
        delFirst(L, P);
    } else if (P == L.last) {
        delLast(L, P);
    } else {
        delAfter(L, P, P->prev);
    }
    dealokasi(P);
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;
    if (P == Nil) {
        return;
    }
    if (L.first == L.last) {
        CreateListAnak(L);
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (P == Nil) {
        return;
    }
    if (L.first == L.last) {
        CreateListAnak(L);
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) {
        return;
    }
    P = Prec->next;
    if (P == L.last) {
        delLastAnak(L, P);
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) {
        cout << "Anak " << X << " tidak ditemukan" << endl;
        return;
    }
    if (P == L.first) {
        delFirstAnak(L, P);
    } else if (P == L.last) {
        delLastAnak(L, P);
    } else {
        delAfterAnak(L, P, P->prev);
    }
    dealokasiAnak(P);
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List kosong" << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "Induk " << P->info << " -> anak : ";
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "-" << endl;
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << P->info << " ";
        P = P->next;
    }
    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
```
### main.cpp
```C++
#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    address P, Q;
    address_anak A;
    CreateList(L);

    cout << "== Insert Induk ==" << endl;
    insertFirst(L, alokasi(2));
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(4));
    insertAfter(L, alokasi(3), findElm(L, 2));
    printInfo(L);

    cout << "\n== Insert Anak ==" << endl;
    P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(12));
    insertFirstAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(14));
    insertAfterAnak(P->lanak, alokasiAnak(13), findElm(P->lanak, 12));

    Q = findElm(L, 2);
    insertLastAnak(Q->lanak, alokasiAnak(21));
    insertLastAnak(Q->lanak, alokasiAnak(22));

    insertLastAnak(findElm(L, 4)->lanak, alokasiAnak(41));
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;
    cout << "Jumlah anak induk 1 : " << nbListAnak(P->lanak) << endl;

    cout << "\n== Pencarian ==" << endl;
    A = findElm(P->lanak, 13);
    if (A != Nil) {
        cout << "Anak 13 ditemukan di induk 1" << endl;
        cout << "Elemen sebelum anak 13 : " << findBeforeAnak(P->lanak, 13, A)->info << endl;
    }
    cout << "Elemen sebelum induk 2 : " << findBefore(L, Q)->info << endl;
    cout << "Induk 2 ada di list : " << (fFindElm(L, Q) ? "ya" : "tidak") << endl;
    cout << "Anak 13 ada di induk 2 : " << (fFindElmanak(Q->lanak, A) ? "ya" : "tidak") << endl;

    cout << "\n== Delete Anak ==" << endl;
    delFirstAnak(P->lanak, A);
    dealokasiAnak(A);
    delLastAnak(P->lanak, A);
    dealokasiAnak(A);
    delAfterAnak(P->lanak, A, P->lanak.first);
    dealokasiAnak(A);
    delPAnak(Q->lanak, 22);
    printInfo(L);

    cout << "\n== Delete Induk ==" << endl;
    delFirst(L, P);
    dealokasi(P);
    delLast(L, P);
    dealokasi(P);
    printInfo(L);
    delAfter(L, P, L.first);
    dealokasi(P);
    printInfo(L);
    delP(L, 2);
    printInfo(L);

    cout << "\n== Delete All ==" << endl;
    insertLast(L, alokasi(5));
    insertLastAnak(L.first->lanak, alokasiAnak(51));
    delAll(L);
    printInfo(L);

    return 0;
}
```
penjelasan unguided 1 : Di unguided ini saya bikin ADT Multi Linked List yang dibagi jadi multilist.h, multilist.cpp, sama main.cpp. List induk dan list anak dua-duanya doubly linked list, jadi tiap elemen punya next dan prev, dan list-nya punya first dan last. Bedanya, elemen induk punya satu atribut tambahan yaitu lanak, isinya list anak milik induk itu.

Ada beberapa bagian header di modul yang saya sesuaikan supaya bisa dicompile. Tipe `boolean` tidak ada di C++, jadi saya tambah `typedef bool boolean`. Parameter `list` pada printInfo dan nbList saya ganti jadi `listinduk` karena tipe `list` tidak pernah didefinisikan. Info pada elemen induk saya ubah dari `infotypeanak` ke `infotypeinduk` biar sesuai (dua-duanya tetap integer).

alokasi bikin elemen induk baru sekaligus mengosongkan list anaknya. Fungsi insert (first, after, last) menyambungkan pointer next dan prev, lalu memperbarui first atau last kalau elemennya ada di ujung. Fungsi delFirst, delLast, dan delAfter cuma melepas elemen dari list dan mengembalikan alamatnya lewat P, jadi di main masih perlu dipanggil dealokasi. Kalau delP dan delPAnak mencari berdasarkan info lalu langsung dealokasi. Saat induk di-dealokasi, semua anaknya dihapus dulu supaya tidak ada memori yang tertinggal. findElm ada dua versi dengan nama yang sama (function overloading), dibedakan dari tipe list yang dikirim.

Di main saya insert induk sampai urutannya 1, 2, 3, 4. Induk 1 diisi anak 11, 12, 13, 14, induk 2 diisi 21 dan 22, induk 4 diisi 41, dan induk 3 sengaja dikosongkan. Setelah delete first, last, dan after pada anak induk 1, yang tersisa cuma 12, dan anak 22 di induk 2 hilang karena delPAnak. Lalu induk dihapus satu per satu sampai list kosong, terakhir delAll dicoba dengan menambah data baru dulu.
### Output Unguided 1 :
![Screenshot Output Unguided 1](https://github.com/raysarahma/109082500167_Struktur-Data_Modul13/blob/main/output/output-unguide1.png)

### Unguided 2
### 2. Buatlah ADT circular list di dalam file "circularlist.h" dengan infotype mahasiswa (nama, nim, jenis_kelamin, ipk), beserta 11 fungsi/prosedur: createList, alokasi, dealokasi, insertFirst, insertAfter, insertLast, deleteFirst, deleteAfter, deleteLast, findElm (berdasarkan nim), dan printInfo. Buat implementasinya di "circularlist.cpp", lalu coba di "main.cpp" menggunakan fungsi createData.

### circularlist.h
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address first;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```
### circularlist.cpp
```C++
#include "circularlist.h"

void createList(List &L) {
    L.first = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

// cari elemen terakhir, yaitu yang next-nya kembali ke first
static address cariLast(List L) {
    address Q = L.first;
    while (Q->next != L.first) {
        Q = Q->next;
    }
    return Q;
}

void insertFirst(List &L, address P) {
    if (L.first == Nil) {
        L.first = P;
        P->next = P;
    } else {
        address last = cariLast(L);
        P->next = L.first;
        last->next = P;
        L.first = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (L.first == Nil || Prec == Nil) {
        cout << "Prec tidak ada" << endl;
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (L.first == Nil) {
        insertFirst(L, P);
    } else {
        address last = cariLast(L);
        last->next = P;
        P->next = L.first;
    }
}

void deleteFirst(List &L, address &P) {
    P = L.first;
    if (P == Nil) {
        return;
    }
    if (P->next == P) {
        L.first = Nil;
    } else {
        address last = cariLast(L);
        L.first = P->next;
        last->next = L.first;
    }
    P->next = Nil;
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (L.first == Nil || Prec == Nil) {
        return;
    }
    if (Prec->next == L.first) {
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.first == Nil) {
        return;
    }
    if (L.first->next == L.first) {
        deleteFirst(L, P);
    } else {
        address Q = L.first;
        while (Q->next->next != L.first) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.first;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.first == Nil) {
        return Nil;
    }
    address P = L.first;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.first);
    return Nil;
}

void printInfo(List L) {
    if (L.first == Nil) {
        cout << "List kosong" << endl;
        return;
    }
    address P = L.first;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.first);
}
```
### main.cpp
```C++
#include <iostream>
#include "circularlist.h"

using namespace std;

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    /**
    * PR : mengalokasikan sebuah elemen list dengan info sesuai input
    * FS : address P menunjuk elemen dengan info sesuai input
    */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    // tambahan: mencoba fungsi delete
    cout << "coba delete first, last, dan after" << endl;
    deleteFirst(L, P1);
    cout << "dihapus (first) : " << P1->info.nama << endl;
    dealokasi(P1);

    deleteLast(L, P1);
    cout << "dihapus (last)  : " << P1->info.nama << endl;
    dealokasi(P1);

    x.nim = "03";
    P2 = findElm(L, x);
    deleteAfter(L, P2, P1);
    cout << "dihapus (after " << P2->info.nama << ") : " << P1->info.nama << endl;
    dealokasi(P1);

    cout << endl << "isi list sekarang :" << endl;
    printInfo(L);

    // kosongkan list sebelum program selesai
    while (L.first != Nil) {
        deleteFirst(L, P1);
        dealokasi(P1);
    }

    return 0;
}
```
penjelasan unguided 2 : Di unguided ini dibuat circular linked list untuk data mahasiswa. Soalnya menyebut Multi Linked list dan Doubly Linked list, tapi tipe data yang diberikan cuma punya `next` dan `First`, jadi saya buat sebagai circular singly linked list sesuai tipe data dan nama filenya.

createList membuat first bernilai Nil. Kalau elemennya cuma satu, next-nya menunjuk ke dirinya sendiri. Karena struct List tidak menyimpan last, saya buat fungsi bantu cariLast yang jalan sampai ketemu elemen yang next-nya first. Fungsi ini dipakai di insertFirst, insertLast, dan deleteFirst supaya elemen terakhir tetap menunjuk ke first yang benar. findElm membandingkan nim satu per satu pakai do-while dan mengembalikan Nil kalau tidak ketemu. printInfo juga pakai do-while supaya berhenti setelah satu putaran.

Ada penyesuaian di main.cpp. Kalau diketik persis seperti Gambar 13-10, urutan NIM yang keluar adalah 01, 02, 08, 04, 05, 06, 07, 03, tidak sama dengan Gambar 13-11 yang urut 01 sampai 08. Jadi nim yang dicari sebelum insert Cindi saya ganti ke "02" dan sebelum insert Hilmi saya ganti ke "07". Selain itu, jenis kelamin Hilmi di kode modul adalah 'p' tapi di gambar output tertulis 'l', di sini saya tetap ikut kodenya. Variabel A, B, dan L2 tidak saya tulis karena tidak dipakai.

Fungsi delete tidak dipanggil di main modul, jadi saya tambahkan sendiri di bagian bawah. deleteFirst menghapus Ali, deleteLast menghapus Hilmi, dan deleteAfter pada Cindi menghapus Danu, sehingga sisanya Bobi, Cindi, Eli, Fahmi, dan Gita.
### Output Unguided 2 (1):
![Screenshot Output Unguided 2 ke-1](https://github.com/raysarahma/109082500167_Struktur-Data_Modul13/blob/main/output/output-unguide2(1).png)
### Output Unguided 2 (2):
![Screenshot Output Unguided 2 ke-2](https://github.com/raysarahma/109082500167_Struktur-Data_Modul13/blob/main/output/output-unguide2(2).png)
### Output Unguided 2 (3):
![Screenshot Output Unguided 2 ke-3](https://github.com/raysarahma/109082500167_Struktur-Data_Modul13/blob/main/output/output-unguide2(3).png)

## Kesimpulan
Dari praktikum modul 13 ini saya belajar bahwa Multi Linked List dipakai untuk data yang punya hubungan induk dan anak, karena tiap elemen induk bisa menyimpan list anaknya sendiri. Operasi pada list anak harus diawali dengan mencari induknya, dan saat induk dihapus semua anaknya juga harus dihapus supaya tidak ada memori yang tertinggal. Saya juga belajar circular linked list, yaitu list yang elemen terakhirnya menunjuk kembali ke elemen pertama. Karena tidak ada Nil di ujungnya, kondisi berhenti saat traversal harus dicek dengan membandingkan ke first. Selain itu, kasus list kosong, list berisi satu elemen, dan elemen di ujung harus diperhatikan di setiap fungsi insert dan delete supaya pointernya tidak putus.

## Referensi
[1] Telkom University. (n.d.). Modul 13 Multi Linked List, Modul Praktikum Struktur Data. Fakultas Informatika, Telkom University.<br/>
[2] GeeksforGeeks. (n.d.). Introduction to Multi Linked List. Diakses melalui https://www.geeksforgeeks.org/?p=789135.<br/>
[3] GeeksforGeeks. (n.d.). Introduction to Circular Linked List. Diakses melalui https://www.geeksforgeeks.org/?p=142787.<br/>