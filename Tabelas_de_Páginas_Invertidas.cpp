#include <iostream>
#include <vector>

using namespace std;

struct InvertedEntry {
    int pid;
    int logicalPage;
    bool active;
};

class InvertedPageTable {
private:
    vector<InvertedEntry> ram;
    int numFrames;

public:
    InvertedPageTable(int frames) : numFrames(frames) {
        ram.resize(frames, {-1, -1, false});
    }

    // Requisito: Simular a inserção (Mapeamento de Pagina Logica para Frame)
    void mapPage(int frame, int pid, int logicalPage) {
        if (frame >= 0 && frame < numFrames) {
            ram[frame] = {pid, logicalPage, true};
            cout << "[Mapeamento] Frame " << frame << " agora hospeda PID " << pid 
                 << " Pagina " << logicalPage << endl;
        } else {
            cout << "[Erro] Frame " << frame << " invalido." << endl;
        }
    }

    // Requisito: Simular a busca (Retorna Frame ou Page Fault)
    void searchPage(int pid, int logicalPage) {
        for (int i = 0; i < numFrames; i++) {
            if (ram[i].active && ram[i].pid == pid && ram[i].logicalPage == logicalPage) {
                cout << "[Busca] PID " << pid << " Pagina " << logicalPage 
                     << " encontrada no Frame: " << i << endl;
                return;
            }
        }
        cout << "[Busca] Page Fault: Pagina " << logicalPage << " do PID " << pid 
             << " nao esta na RAM." << endl;
    }
};

int main() {
    InvertedPageTable ipt(16); // RAM com 16 frames
    ipt.mapPage(2, 101, 5);    // Frame 2 recebe Pagina 5 do PID 101
    ipt.mapPage(10, 101, 6);   // Frame 10 recebe Pagina 6 do PID 101
    
    ipt.searchPage(101, 5);
    ipt.searchPage(101, 6);
    ipt.searchPage(101, 99); // Nao mapeada
    return 0;
}