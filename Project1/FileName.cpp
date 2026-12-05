#include <iostream>
#include <memory>
#include <string>
#include <vector>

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

class FileSystem {
public:
    void save(ostream& out) const;
    void load(istream& in);
};

class Shell {
public:
    void run();
    void executeCommand(const string& command);
};

int main() {

    return 0;
}