#include <iostream>
using namespace std;

struct Song {
    string title;
    string artist;
    int ratings[3];
    Song* next;
    Song* prev;
};

Song* first = NULL;
Song* last = NULL;
Song* now = NULL;

// şarkı ekleme
void add(string t, string a, int r1, int r2, int r3) {
    Song* s = new Song;

    s->title = t;
    s->artist = a;
    s->ratings[0] = r1;
    s->ratings[1] = r2;
    s->ratings[2] = r3;
    s->next = NULL;
    s->prev = NULL;

    if (first == NULL) {
        first = last = now = s;
    } else {
        last->next = s;
        s->prev = last;
        last = s;
    }
}

// sonraki şarkıya geç
void nextSong() {
    if (now != NULL && now->next != NULL) {
        now = now->next;
    } else {
        cout << "Sonraki sarki yok\n";
    }
}

// önceki şarkıya geç
void prevSong() {
    if (now != NULL && now->prev != NULL) {
        now = now->prev;
    } else {
        cout << "Onceki sarki yok\n";
    }
}

// mevcut şarkıyı sil
void removeNow() {
    if (now == NULL) return;

    Song* temp = now;

    if (now == first && now == last) {
        first = last = now = NULL;
    }
    else if (now == first) {
        first = first->next;
        first->prev = NULL;
        now = first;
    }
    else if (now == last) {
        last = last->prev;
        last->next = NULL;
        now = last;
    }
    else {
        now->prev->next = now->next;
        now->next->prev = now->prev;
        now = now->next;
    }

    delete temp;
}

// listeyi yazdır
void show() {
    Song* temp = first;

    while (temp != NULL) {

        if (temp == now)
            cout << "-> ";
        else
            cout << "   ";

        cout << temp->title << " - " << temp->artist << " | Puanlar: ";

        for (int i = 0; i < 3; i++) {
            cout << temp->ratings[i] << " ";
        }

        cout << endl;
        temp = temp->next;
    }
}

int main() {

    add("Patience", "Guns N' Roses", 10, 9, 10);
    add("November Rain", "Guns N' Roses", 10, 10, 10);
    add("Numb", "Linkin Park", 9, 8, 9);

    cout << "Liste:\n";
    show();

    cout << "\nNext:\n";
    nextSong();
    show();

    cout << "\nSilme:\n";
    removeNow();
    show();

    cout << "\nPrev:\n";
    prevSong();
    show();

    return 0;
}
