#pragma once
#include "VisitorInterface.H"
#include <string>
#include <fstream>
namespace dom
{
	class ConcreteVisitorMinimal : public virtual VisitorInterface
	{
	private:
		std::fstream file;
		int indentationLevel;
	public:
		ConcreteVisitorMinimal(const std::string& filename);
		virtual ~ConcreteVisitorMinimal();
		virtual void VisitAttribute(Attr* element);
		virtual void VisitDocument(Document* element);
		virtual void VisitElement(Element* element);
		virtual void VisitText(Text* element);
	};
}