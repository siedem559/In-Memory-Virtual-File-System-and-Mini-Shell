#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

class Node {
public:
    virtual ~Node() = default;

    virtual string getName() const = 0;
    virtual unique_ptr<Node> clone() const = 0;
};

class Directory : public Node {
public:
    string getName() const override {
        return Name;
    }
    unique_ptr<Node> clone() const override {
        return nullptr;
    }

    Directory(const string& name, Directory* parent = nullptr) {
        Name = name;
        Parent = parent;
    }

    void add(unique_ptr<Node> node) {
        ChildList.push_back(move(node));
    }

    void remove(const string& name) {
        for (size_t i = 0; i < ChildList.size(); i++) {
            if (ChildList[i]->getName() == name) {
                ChildList.erase(ChildList.begin() + i);
                return;
            }
        }
    }

    Node* findChild(const string& name) const {
        for (const auto& child : ChildList) {
            if (child->getName() == name) {
                return child.get();
            }
        }
        return nullptr;
    }

    Directory* getParent() const {
        return Parent;
    }

    void list() const {
        for (const auto& child : ChildList) {
            cout << child->getName() << "\n";
        }
    }

private:
    string Name;
    Directory* Parent;
    vector<unique_ptr<Node>> ChildList;
};

class FileSystem {
public:
    void save(ostream& out) const;
    void load(istream& in);

    FileSystem() {
        root = make_unique<Directory>("/", nullptr);
        currentDir = root.get();
    }

    void ls() const {
        currentDir->list();
    }

    void cd(const string& name) {
        if (name == "..") {
            if (currentDir->getParent() != nullptr) {
                currentDir = currentDir->getParent();
                return;
            }
            else { throw runtime_error("You already are at the root"); }
        }

        if (name == "/") {
            while (currentDir->getParent() != nullptr) {
                currentDir = currentDir->getParent();
            }
            return;
        }

        Node* node = currentDir->findChild(name);
        if (node == nullptr) { throw runtime_error("Directory not found"); }

        Directory* target = dynamic_cast<Directory*>(node);
        if (target != nullptr) {
            currentDir = target;
        }
        else { throw runtime_error("Not a directory"); }
    }

    void mkdir(string Name) {
        if (currentDir->findChild(Name) == nullptr) {
            currentDir->add(make_unique<Directory>(Name, currentDir));
        }
        else { throw runtime_error("Folder already exists"); }
    }

    void rm(const string& name ) {
        if (currentDir->findChild(name) != nullptr) {
                currentDir->remove(name);
        }
        else { throw runtime_error("Directory not found"); }
    }

private:
    unique_ptr<Directory> root;
    Directory* currentDir;
};

class Shell {
public:
    void run();
    void executeCommand(const string& command);
};

class File : public Node {
public:
    virtual string read() const = 0;
    virtual void write(const string& content) = 0;
};

class Runnable {
public:
    virtual ~Runnable() = default;
    virtual void run() = 0;
};

class ExecutableFile : public File, public Runnable {
public:
    string getName() const override;
    unique_ptr<Node> clone() const override;
    string read() const override;
    void write(const string& content) override;
    void run() override;
};

class EncryptedFile : public File {
public:
    string getName() const override;
    unique_ptr<Node> clone() const override;
    string read() const override;
    void write(const string& content) override;

    void encrypt();
    void decrypt();
};

int main() {
    FileSystem fs;

    try {
        fs.mkdir("files");
        fs.mkdir("adam");
        fs.cd("fiales");
        fs.mkdir("epstin files");
        fs.cd("/");
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    cout << "Zawartosc katalogu:" << endl;
    fs.ls();

    return 0;
}