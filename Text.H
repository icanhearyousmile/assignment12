#pragma once

#include <string>

#include "Node.H"
#include <memory>

namespace dom
{
	class Document;
	class TextImpl;

	class Text : public virtual Node
	{
	private:		
		std::unique_ptr<TextImpl> impl;
	public:
		virtual ~Text();
		Text(const std::string value, Document* document);

		virtual const std::string &	getData(void);
		virtual const std::string &	getValue(void);		
	};
};