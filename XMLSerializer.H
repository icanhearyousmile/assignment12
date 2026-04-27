#pragma once

#include <string>
#include <fstream>
#include <ios>

#include "Node.H"

class XMLSerializer
{
private:
	std::fstream file;
	int indentationLevel;
protected:
	virtual void serializeDocument(dom::Node* node);
	virtual void serializeElement(dom::Node* node);
	virtual void serializeAttribute(dom::Node* node);
	virtual void serializeText(dom::Node* node);
	virtual void serializeNewline();
	virtual void serializeIndentation();
	virtual void serializeAttributeSpace();
public:
	XMLSerializer(const std::string & filename) : indentationLevel(0), file(filename.c_str(), std::ios_base::out)	{}
	virtual ~XMLSerializer() {}

	virtual void serialize(dom::Node * node);
	
};

class XMLSerializerMinimal : public virtual XMLSerializer
{
protected:
	void serializeNewline() override {};
	void serializeIndentation() override {};
	void serializeAttributeSpace() override {};
public:
	XMLSerializerMinimal(const std::string& filename) : XMLSerializer(filename) {}
	virtual ~XMLSerializerMinimal() {}	
};
