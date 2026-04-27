#include "Text.H"
#include "TextImpl.H"
namespace dom
{
	Text::Text(const std::string value, Document* document) : Node("", Node::NodeType::TEXT_NODE, document)
	{
		impl = std::make_unique<TextImpl>(value, this);
	}
	Text::~Text()
	{
	}
	const std::string& Text::getData(void)
	{
		return impl->getData();
	}

	const std::string& Text::getValue(void)
	{
		return impl->getData();
	}
}