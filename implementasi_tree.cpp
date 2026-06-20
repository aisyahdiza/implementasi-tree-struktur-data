#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

struct Folder{
	string name;
	Folder* parent;
	vector<Folder*> children;
	
	Folder(string folderName, Folder* parentFolder = nullptr){
		name = folderName;
		parent = parentFolder;
	}
};

class FileSystem{
private:
	Folder* root;
	
	void deleteTree(Folder* node){
		if(!node) return;
		for(Folder* child : node->children){
			deleteTree(child);
		}
		delete node;
	}
	
	void printHierarchy(Folder* node, string indent){
		if(!node) return;
		cout << indent << "+-- " << node->name << endl;
		for(Folder* child : node->children){
			printHierarchy(child, indent + "	");
		}
	}
	
	Folder* findFolder(Folder* startNode, string targetName){
		if(!startNode) return nullptr;
		if(startNode->name == targetName) return startNode;
		
		queue<Folder*> q;
		q.push(startNode);
		
		while(!q.empty()){
			Folder* current = q.front();
			q.pop();
			
			if(current->name == targetName) return current;
			
			for(Folder* child : current->children){
				q.push(child);
			}
		}
		return nullptr;
	}
	
	int countFolder(Folder* node){
		if(!node) return 0;
		int count = 1;
		for(Folder* child : node->children){
			count += countFolder(child);
		}
		return count;
	}
	
	void preorder(Folder* node){
		if(!node) return;
		cout << node->name << " ";
		for(Folder* child : node->children){
			preorder(child);
		}
	}
	
	void postorder(Folder* node){
		if(!node) return;
		for(Folder* child : node->children){
			postorder(child);
		}
		cout << node->name << " ";
	}
	
public:
	FileSystem(){
		root = new Folder("root");
	}
	
	~FileSystem(){
		deleteTree(root);
	}
	
	bool createFolder(string parentName, string newFolderName){
		Folder* parentNode = findFolder(root, parentName);
		if(!parentNode){
			cout << "Error: Folder induk '" << parentName << "' tidak ditemukan!\n";
			return false;
		}
		
		for(Folder* child : parentNode->children){
			if(child->name == newFolderName){
				cout << "Error: Folder '" << newFolderName << "' sudah ada di dalam '" << parentName << "'!\n";
				return false;
			}
		}
		
		Folder* newFolder = new Folder(newFolderName, parentNode);
		parentNode->children.push_back(newFolder);
		return true;
	}
	
	bool removeFolder(string folderName){
		if(folderName == "root"){
			cout << "Error: Folder 'root' tidak boleh dihapus!" << endl;
			return false;
		}
		Folder* targetNode = findFolder(root, folderName);
		if(!targetNode){
			cout << "Error: Folder '" << folderName << "' tidak ditemukan!" << endl;
			return false;
		}
		
		Folder* parentNode = targetNode->parent;
		for(auto it = parentNode->children.begin(); it != parentNode->children.end(); ++it){
			if((*it)->name == folderName){
				parentNode->children.erase(it);
				break;
			}
		}
		deleteTree(targetNode);
		return true;
	}
	
	void showDirectory(){
		cout << "\n=== STRUKTUR DIREKTORI ===\n";
		printHierarchy(root, "");
	}
	
	void searchFolder(string folderName){
		Folder* result = findFolder(root, folderName);
		if(result){
			cout << "Folder '" << folderName << "' Ditemukan.\n";
		}else{
			cout << "Folder '" << folderName << "' Tidak ditemukan.\n";
		}
	}
	
	int countFolders(){
		return countFolder(root);
	}
	
	void showFullPath(string folderName){
		Folder* target = findFolder(root, folderName);
		if(!target){
			cout << "Error: Folder '" << folderName << "' tidak ditemukan untuk melihat path!\n";
			return;
		}
		
		vector<string> path;
		Folder* current = target;
		while(current != nullptr){
			path.push_back(current->name);
			current = current->parent;
		}
		
		cout << "Full Path: ";
		for(int i = path.size() - 1; i >= 0; i--){
			cout << "/" << path[i];
		}
		cout << "\n";
	}
	
	void showTraversal(){
		cout << "Preorder Traversal : ";
		preorder(root);
		cout << "\n";
		
		cout << "Postorder Traversal : ";
		postorder(root);
		cout << "\n";
	}
};

int main(){
	FileSystem fs;
	
	fs.createFolder("root", "Documents");
	fs.createFolder("root", "Downloads");
	fs.createFolder("root", "Music");
	
	fs.createFolder("Documents", "Tugas_Kuliah");
	fs.createFolder("Documents", "Struktur_Data");
	
	fs.showDirectory();
	
	fs.showFullPath("Struktur_Data");
	
	cout << "Total Jumlah Folder: " << fs.countFolders() << endl;
	
	fs.searchFolder("Tugas_Kuliah");
	fs.searchFolder("Game");
	
	cout << "\nHASIL TRAVERSAL TREE\n";
	fs.showTraversal();
	
	cout << "\nMenghapus folder 'Documents' \n";
	fs.removeFolder("Documents");
	
	fs.showDirectory();
	cout << "Total Jumlah Folder: " << fs.countFolders() << endl;
	
	return 0;
}