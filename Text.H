#pragma once

#include "Node.H"
#include "ComponentInterface.H"
#include <memory>
#include <string>

namespace dom
{
	class Document;
	class TextImpl;

	class Text : public virtual Node, public virtual ComponentInterface
	{
	private:		
		std::unique_ptr<TextImpl> impl;
	public:
		virtual ~Text();
		Text(const std::string value, Document* document);

		virtual const std::string &	getData(void);
		virtual const std::string &	getValue(void);
		virtual void Accept(VisitorInterface* visitor) override;
	};
};