#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // Untuk std::setw dan std::left
#include <limits>  // Untuk std::numeric_limits
#include <algorithm> // Untuk std::max

struct Node {
    std::string nik;
    std::string name;
    std::string position;
    std::vector<Node*> children;
    Node(std::string nik, std::string name, std::string position){
        this->nik = nik;
        this->name = name;
        this->position = position;
    }
};

class OrgTree {
    public:
        Node* root;
        OrgTree(){
            root = nullptr;
        }
        void insertNode(Node* newNode, Node* parent){
            if(parent == nullptr){
                root = newNode;
            } else {
                parent->children.push_back(newNode);
            }
            std::cout << "Data Berhasil DiInput: " << newNode->name << std::endl;
        }
        Node* findNodeByName(Node* startNode, const std::string& name){
            if(startNode == nullptr){
                return nullptr;
            }
            if(startNode->position.find(name) != std::string::npos){
                return startNode;
            }
            for (Node* child : startNode->children) {
                Node* found = findNodeByName(child, name);
                if (found != nullptr) {
                    return found;
                }
            }
            return nullptr;
        }
        void printTree(Node* node, int level = 0) {
            if (node == nullptr) {
                return;
            }
            // Buat indentasi sesuai level
            for (int i = 0; i < level; i++) {
                std::cout << "  ";
            }
            // Tampilkan data node
            std::cout << "|-- " << node->name << " (" << node->position << ") [NIK: " << node->nik << "]" << std::endl;
            // Panggil fungsi secara rekursif untuk setiap anak
            for (Node* child : node->children) {
                printTree(child, level + 1);
            }
        }
        void collectNodes(Node* node, std::vector<Node*>& allNodes) {
            if (node == nullptr) return;
            allNodes.push_back(node);
            for (Node* child : node->children) {
                collectNodes(child, allNodes);
            }
        }
        void printAsTable(Node* startNode) {
            int index = 1;
            if (startNode == nullptr) {
                std::cout << "Struktur organisasi masih kosong." << std::endl;
                return;
            }
            
            std::vector<Node*> allNodes;
            collectNodes(startNode, allNodes);

            // Menentukan lebar kolom
            int nikWidth = 3, nameWidth = 4, positionWidth = 8, indexWidth = 3;
            for (const auto& node : allNodes) {
                std::string indexWidthStr = std::to_string(index);
                indexWidth = std::max(indexWidth, (int)indexWidthStr.length());
                nikWidth = std::max(nikWidth, (int)node->nik.length());
                nameWidth = std::max(nameWidth, (int)node->name.length());
                positionWidth = std::max(positionWidth, (int)node->position.length());
            }

            // Cetak header tabel
            std::cout << std::left << std::setw(nikWidth + 2) << "No." << std::left << std::setw(nikWidth + 2) << "NIK"
                    << std::left << std::setw(nameWidth + 2) << "Nama"
                    << std::left << std::setw(positionWidth + 2) << "Jabatan" << std::endl;
            
            // Cetak garis pemisah
            std::cout << std::string(nikWidth + nameWidth + positionWidth + 6, '-') << std::endl;

            // Cetak data setiap node
            for (const auto& node : allNodes) {
                std::cout << std::left << std::setw(indexWidth + 2) << index << std::left << std::setw(nikWidth + 2) << node->nik
                        << std::left << std::setw(nameWidth + 2) << node->name
                        << std::left << std::setw(positionWidth + 2) << node->position << std::endl;
                index++;
            }
        }

    private:
};
int main(){
    OrgTree tree;
    char pilihan;
    int intPilihan;
     // Level 1: Direktur (Root)
    Node* direktur = new Node("101010", "Agus", "Direktur");
    tree.insertNode(direktur, nullptr);
    
    // Level 2: Anak-anak dari Direktur
    Node* kadivPenerbitan = new Node("101030", "Cecep", "Kepala Devisi Penerbitan");
    tree.insertNode(kadivPenerbitan, direktur);
    
    Node* kadivPemasaran = new Node("102000", "Fajar", "Kepala Devisi Pemasaran");
    tree.insertNode(kadivPemasaran, direktur);

    // Level 3: Anak-anak dari Kepala Devisi Penerbitan (Cecep)
    Node* stafISBN = new Node("101080", "Budi", "Staf Pengurusan ISBN");
    tree.insertNode(stafISBN, kadivPenerbitan);
    
    Node* stafAdministrasi = new Node("101090", "Ali Oncom", "Staf Administasi");
    tree.insertNode(stafAdministrasi, kadivPenerbitan);
    
    Node* stafKeuangan = new Node("101100", "Cindy", "Staf Keuangan");
    tree.insertNode(stafKeuangan, kadivPenerbitan);

    // Level 3: Anak-anak dari Kepala Devisi Pemasaran (Fajar)
    Node* stafPromosi = new Node("102010", "Dian", "Staf Promosi");
    tree.insertNode(stafPromosi, kadivPemasaran);

    Node* stafRiset = new Node("102020", "Eko", "Staf Riset Pasar");
    tree.insertNode(stafRiset, kadivPemasaran);

    // Level 4: Anak dari Staf Promosi (Dian)
    Node* koorPromosi = new Node("102011", "Gita", "Koordinator Promosi");
    tree.insertNode(koorPromosi, stafRiset);

    std::string nik, name, position, parent_nik;
    do {
        std::cout << "\n=============================" << std::endl;
        std::cout << "DATA ORGANISASI" << std::endl;
        std::cout << "=============================" << std::endl;
        std::cout << "1. Input Data" << std::endl;
        std::cout << "2. Cetak Data Struktur Organisasi" << std::endl;
        std::cout << "3. Cari & Cetak Data Unit" << std::endl;
        std::cout << "4. Keluar" << std::endl;
        std::cout << "=============================" << std::endl;
        std::cout << "Masukkan Pilihan [1...4]: ";
        std::cin >> pilihan;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear rest of line


        switch (pilihan) {
            case '1': {
                std::cout << "\nINPUT DATA UNIT" << std::endl;
                std::cout << "==============================================" << std::endl;
                std::cout << "NIM\t\t= ";
                std::getline(std::cin, nik);
                std::cout << "NAMA\t\t= ";
                std::getline(std::cin, name);
                std::cout << "JABATAN\t= ";
                std::getline(std::cin, position);
                std::cout << "Masukkan Parent Jabatan (Kosongkan jika Root) = ";
                std::getline(std::cin, parent_nik);
                intPilihan = 1;
                Node* newNode = new Node(nik, name, position);
                if (parent_nik.empty()) {
                    if (tree.root == nullptr) {
                        tree.insertNode(newNode, nullptr);
                        std::cout << "Unit berhasil ditambahkan sebagai Root." << std::endl;
                    } else {
                        std::cout << "Root sudah ada. Unit baru harus memiliki parent." << std::endl;
                        delete newNode;
                    }
                } else {
                    Node* parent = tree.findNodeByName(tree.root, parent_nik);
                    if (parent != nullptr) {
                        tree.insertNode(newNode, parent);
                        std::cout << "Unit berhasil ditambahkan." << std::endl;
                    } else {
                        std::cout << "Parent Jabatan tidak ditemukan." << std::endl;
                        delete newNode;
                    }
                }
                break;
            }
            case '2':
                std::cout << "\nDATA STRUKTUR ORGANISASI" << std::endl;
                std::cout << "=====================================" << std::endl;
                if (tree.root != nullptr) {
                    tree.printAsTable(tree.root);
                } else {
                    std::cout << "Struktur organisasi masih kosong." << std::endl;
                }
                intPilihan = 2;
                break;
            case '3': {
                int cari_pilihan;
                std::string input_cari;
                std::cout << "\nCARI DATA BERDASARKAN:" << std::endl;
                // std::cout << "1. Nama" << std::endl;
                // std::cout << "Pilihan: ";
                // std::cin >> cari_pilihan;
                // std::cin.ignore();
                intPilihan = 3;
                std::cout << "Masukkan kata kunci: ";
                std::getline(std::cin, input_cari);
                
                Node* unit_node = nullptr;
                // if (cari_pilihan == 1) {
                    unit_node = tree.findNodeByName(tree.root, input_cari);
                // } else if (cari_pilihan == 2) {
                    // unit_node = tree.findNodeByNim(tree.root, input_cari);
                // }
                
                if (unit_node != nullptr) {
                    tree.printAsTable(unit_node);
                } else {
                    std::cout << "Unit tidak ditemukan." << std::endl;
                }
                break;
            }
            case '4':
            case 'x':
            case 'X':
                intPilihan = 4;
                std::cout << "Terima kasih!" << std::endl;
                break;
            default:
                intPilihan = 4;
                std::cout << "Pilihan tidak valid!" << std::endl;
        }
    } while (intPilihan != 4);
    return 0;
}