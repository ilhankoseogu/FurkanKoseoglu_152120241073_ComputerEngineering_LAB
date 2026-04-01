#include <iostream>
#include <string>

using namespace std;

struct Package {
    string packageID;
    string destinationCity;
    int dimensions[3];
    Package* next;
};

struct Courier {
    string courierName;
    string vehicleType;
};

class PackageStack {
private:
    Package* top;

public:
    PackageStack() {
        top = nullptr;
    }

    void push(string id, string city, int length, int width, int height) {
        Package* newPackage = new Package();
        newPackage->packageID = id;
        newPackage->destinationCity = city;
        newPackage->dimensions[0] = length;
        newPackage->dimensions[1] = width;
        newPackage->dimensions[2] = height;
        
        newPackage->next = top;
        top = newPackage;
        
        cout << "[SISTEM] Paketi depoya eklendi: " << id << " -> " << city << endl;
    }

    Package* pop() {
        if (isEmpty()) {
            return nullptr;
        }
        Package* temp = top;
        top = top->next;
        return temp;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void display() {
        cout << "\n--- BEKLEYEN PAKETLER ---\n";
        if (isEmpty()) {
            cout << "Depoda paket bulunmamaktadir.\n";
            return;
        }
        Package* current = top;
        while (current != nullptr) {
            cout << "Paket ID: " << current->packageID 
                 << " | Hedef: " << current->destinationCity 
                 << " | Boyutlar(UxGxY): " << current->dimensions[0] << "x" << current->dimensions[1] << "x" << current->dimensions[2] << endl;
            current = current->next;
        }
    }
};

class CourierQueue {
private:
    static const int SIZE = 5;
    Courier couriers[SIZE];
    int front;
    int rear;
    int count;

public:
    CourierQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(string name, string type) {
        if (count == SIZE) {
            cout << "[UYARI] Kurye sirasi dolu! " << name << " su an siraya giremez." << endl;
            return;
        }
        rear = (rear + 1) % SIZE;
        couriers[rear].courierName = name;
        couriers[rear].vehicleType = type;
        count++;
        
        cout << "[SISTEM] Kurye kayit oldu: " << name << " (" << type << ")" << endl;
    }

    bool dequeue(Courier& dispatchedCourier) {
        if (isEmpty()) {
            return false;
        }
        dispatchedCourier = couriers[front];
        front = (front + 1) % SIZE;
        count--;
        return true;
    }

    bool isEmpty() {
        return count == 0;
    }

    void display() {
        cout << "\n--- BEKLEYEN KURYELER ---\n";
        if (isEmpty()) {
            cout << "Sirada bekleyen kurye bulunmamaktadir.\n";
            return;
        }
        int index = front;
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". Sirada -> Isim: " << couriers[index].courierName 
                 << " | Arac: " << couriers[index].vehicleType << endl;
            index = (index + 1) % SIZE;
        }
    }
};

void dispatch(PackageStack& pStack, CourierQueue& cQueue) {
    if (pStack.isEmpty()) {
        cout << "\n[HATA] Dagitim basarisiz: Dagitilacak paket yok!" << endl;
        return;
    }
    if (cQueue.isEmpty()) {
        cout << "\n[HATA] Dagitim basarisiz: Bekleyen kurye yok!" << endl;
        return;
    }

    Courier currentCourier;
    cQueue.dequeue(currentCourier);

    Package* currentPackage = pStack.pop();

    cout << "\n>>>>>>>> DAGITIM GERCEKLESTI <<<<<<<<" << endl;
    cout << "Kurye: " << currentCourier.courierName << " (" << currentCourier.vehicleType << ")" << endl;
    cout << "Teslim Edilen Paket: " << currentPackage->packageID << " -> " << currentPackage->destinationCity << endl;
    cout << ">>>>>>>>>>>>>>>>>>><<<<<<<<<<<<<<<<<<" << endl;

    delete currentPackage;
}

int main() {
    PackageStack depoSistemi;
    CourierQueue kuryeSistemi;

    cout << "=== LOJISTIK VE KARGO SİSTEMİ BASLATILIYOR ===\n\n";

    depoSistemi.push("PKG-001", "Ankara", 30, 20, 15);
    depoSistemi.push("PKG-002", "Istanbul", 50, 40, 30);
    depoSistemi.push("PKG-003", "Izmir", 10, 10, 5);

    kuryeSistemi.enqueue("Ahmet Yilmaz", "Motosiklet");
    kuryeSistemi.enqueue("Ayse Kaya", "Panelvan");
    kuryeSistemi.enqueue("Mehmet Demir", "Kamyonet");

    depoSistemi.display();
    kuryeSistemi.display();

    dispatch(depoSistemi, kuryeSistemi);
    dispatch(depoSistemi, kuryeSistemi);

    cout << "\n=== DAGITIM SONRASI GUNCEL DURUM ===" << endl;
    depoSistemi.display();
    kuryeSistemi.display();

    dispatch(depoSistemi, kuryeSistemi);

    return 0;
}
