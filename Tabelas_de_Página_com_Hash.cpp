#include <iostream>
#include <vector>
#include <list>

using namespace std;

struct HashNode {
    int logicalPage;
    int physicalFrame;
};

class HashedPageTable {
private:
    int tableSize;
    vector<list<HashNode>> table;

    int getHash(int page) { return page % tableSize; }

public:
    HashedPageTable(int size) : tableSize(size), table(size) {}

    // Requisito: Simular a inserção (Mapeamento)
    void mapPage(int logicalPage, int physicalFrame) {
        int index = getHash(logicalPage);
        table[index].push_back({logicalPage, physicalFrame});
        cout << "[Mapeamento] Pagina " << logicalPage << " inserida no indice de hash " << index << endl;
    }

    // Requisito: Simular a busca (Retorna Frame ou Page Fault)
    void searchPage(int logicalPage) {
        int index = getHash(logicalPage);
        for (const auto& node : table[index]) {
            if (node.logicalPage == logicalPage) {
                cout << "[Busca] Pagina " << logicalPage << " encontrada no Frame: " 
                     << node.physicalFrame << endl;
                return;
            }
        }
        cout << "[Busca] Page Fault: Pagina " << logicalPage << " nao encontrada no hash." << endl;
    }
};

int main() {
    HashedPageTable hpt(10);
    hpt.mapPage(123, 88);
    hpt.mapPage(223, 99); // Colisao proposital no indice 3
    
    hpt.searchPage(123);
    hpt.searchPage(223);
    hpt.searchPage(456); // Nao mapeada
    return 0;
}