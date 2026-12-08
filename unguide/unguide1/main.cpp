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