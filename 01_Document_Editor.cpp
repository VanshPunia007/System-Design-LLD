#include<bits\stdc++.h>
using namespace std;
class DocumentElements{
public:
    virtual string render() = 0;
};

class TextElements : public DocumentElements{
private:
    string text;
public:
    TextElements(string text){
        this->text = text;
    }

    string render(){
        return this->text;
    }
};

class NewlineElement : public DocumentElements{
public:
    string render(){
        return "\n";
    }
};

class ImageElement: public DocumentElements{
private:
    string imagePath;
public:
    ImageElement(string imagePath){
        this->imagePath = imagePath;
    }
    string render(){
        return "Image: " + this->imagePath;
    }
};

class Document{
private:
    vector<DocumentElements*> docElements;
public:
    void addElements(DocumentElements* ele){
        docElements.push_back(ele);
    }
    string renderDoc(){
        string result = "";
        for(auto ele: docElements){
            result += ele->render();
        }
        return result;
    }
};
// Abstract class
class Persistence{
public:
    virtual void save(string renderedDoc) = 0;
};

class PDFStorage : public Persistence{
public:
    void save(string renderedDoc){
        // logic to save as pdf
        cout << "Successfully saved as PDF......\n";
    }
};

class DriveStorage: public Persistence{
public:
    void save(string renderedDoc){
        // logic to upload to drive
        cout << "Successfully uploaded to Drive......\n\n";
    }
};

class DocumentEditor{
private:
    Document* doc;
    Persistence* storage;
    string renderedDoc;
public:
    DocumentEditor(Document* doc, Persistence* storage){
        this->doc = doc;
        this->storage = storage;
    }

    void addText(string text){
        TextElements* element = new TextElements(text);
        doc->addElements(element);
    }

    void addImage(string imagePath){
        doc->addElements(new ImageElement(imagePath));
    }

    void addNewline(){
        doc->addElements(new NewlineElement());
    }

    string DocumentRenderer(Document* doc){
        this->renderedDoc = doc->renderDoc();
        return renderedDoc;
    }

    void saveDocument(string renderedDocument){
        storage->save(renderedDocument);
    }
};


int main(){
    Document* document = new Document();
    Persistence* storage = new DriveStorage();

    DocumentEditor* editor = new DocumentEditor(document, storage);
    editor->addNewline();
    editor->addText("####SMARTY####");
    editor->addNewline();
    editor->addText("She is the most beautiful women");
    editor->addNewline();
    editor->addText("I love you soo much");
    editor->addNewline();
    editor->addImage("Smarty.png");
    editor->addNewline();
    editor->addImage("Heart.png");
    editor->addNewline();
    editor->addText("You are the perfect and bestest");
    editor->addNewline();
    editor->addNewline();
    string result = editor->DocumentRenderer(document);
    cout << result;
    editor->saveDocument(result);

    return 0;
}