#include <iostream>
#include <map>

using namespace std;

class HierarchicalPagination {
private:
    // Mapa de diretórios que aponta para um mapa de tabelas de páginas
    // Estrutura: Diretorio[Indice_Dir] -> Tabela[Indice_Tab] -> Frame
    map<int, map<int, int>> pageDirectory;

public:
    // Requisito: Simular a inserção (Mapeamento)
    void mapPage(int logicalPage, int physicalFrame) {
        int dirIndex = (logicalPage >> 10) & 0x3FF; // 10 bits superiores
        int tableIndex = logicalPage & 0x3FF;       // 10 bits inferiores
        
        pageDirectory[dirIndex][tableIndex] = physicalFrame;
        cout << "[Mapeamento] Pagina Logica " << logicalPage 
             << " alocada no Frame " << physicalFrame << endl;
    }

    // Requisito: Simular a busca (Retorna Frame ou Page Fault)
    void searchPage(int logicalPage) {
        int dirIndex = (logicalPage >> 10) & 0x3FF;
        int tableIndex = logicalPage & 0x3FF;

        if (pageDirectory.count(dirIndex) && pageDirectory[dirIndex].count(tableIndex)) {
            cout << "[Busca] Pagina " << logicalPage << " encontrada no Frame: " 
                 << pageDirectory[dirIndex][tableIndex] << endl;
        } else {
            cout << "[Busca] Page Fault: Pagina " << logicalPage << " nao esta mapeada." << endl;
        }
    }
};

int main() {
    HierarchicalPagination hp;
    hp.mapPage(1025, 50); // Pagina 1025 (Dir 1, Tab 1) -> Frame 50
    hp.mapPage(5, 12);    // Pagina 5 (Dir 0, Tab 5) -> Frame 12
    
    hp.searchPage(1025);
    hp.searchPage(5);
    hp.searchPage(999);  // Nao mapeada
    return 0;
}