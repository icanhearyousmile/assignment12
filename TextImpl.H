#pragma once

#include <string>

namespace dom
{
	class Node;
	class TextImpl
	{
	private:
		Node* pimplOuter{ nullptr };
	public:
		TextImpl(const std::string value, Node* outer);
		virtual ~TextImpl();

		virtual const std::string& getData(void);
		virtual const std::string& getValue(void);

	};
}
