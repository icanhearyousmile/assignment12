#include "TextImpl.H"
#include "Node.H"

namespace dom
{
	TextImpl::TextImpl(const std::string value, Node* outer) : pimplOuter(outer)
	{
		pimplOuter->setNodeValue(value);
	}

	TextImpl::~TextImpl()
	{
	}

	const std::string& TextImpl::getData(void)
	{
		return pimplOuter->getNodeValue();
	}

	const std::string& TextImpl::getValue(void)
	{
		return getData();
	}
}