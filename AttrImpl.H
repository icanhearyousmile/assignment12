#pragma once

#include <string>

#include "Node.H"

namespace dom
{
	class Element;
	class Document;

	class AttrImpl
	{
	private:
		Node* pimplOuter{ nullptr };
	public:
		AttrImpl(Node* outer);

		virtual ~AttrImpl();

		virtual const std::string& getName(void);
		virtual const std::string& getValue(void);
		virtual void setValue(const std::string& value);
		virtual Element* getOwnerElement(void);
	};
};


