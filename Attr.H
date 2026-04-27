#pragma once

#include <string>

#include "Node.H"

namespace dom
{
	class AttrImpl;
	class Element;

	class Attr : public virtual Node
	{
	private:
		std::unique_ptr<AttrImpl> impl;
	public:
		Attr(const std::string& tagName, Document* document);
		Attr(const std::string& tagName, const std::string& value, Document* document);
		virtual ~Attr();

		virtual const std::string &	getName(void);
		virtual const std::string &	getValue(void);
		virtual void setValue(const std::string& value);
		virtual Element* getOwnerElement(void);
	};
};
