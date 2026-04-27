#pragma once
#include "Node.H"

namespace dom
{
	class VisitorInterface;
}
class XMLSerializer
{
protected:
	std::unique_ptr<dom::VisitorInterface> visitor;
	XMLSerializer();
public:
	XMLSerializer(const std::string& filename);
	virtual ~XMLSerializer();

	virtual void serialize(dom::Node * node);
	
};

class XMLSerializerMinimal : public virtual XMLSerializer
{
public:
	XMLSerializerMinimal(const std::string& filename);
	virtual ~XMLSerializerMinimal();
};
