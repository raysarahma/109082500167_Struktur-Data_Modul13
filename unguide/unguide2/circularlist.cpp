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