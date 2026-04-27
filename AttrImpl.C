#include "Attr.H"
#include "AttrImpl.H"
namespace dom
{
	AttrImpl::AttrImpl(Node* outer) : pimplOuter(outer)
	{		
	}

	AttrImpl::~AttrImpl()
	{
	}

	const std::string& AttrImpl::getName(void)
	{
		return pimplOuter->getNodeName();
	}

	const std::string& AttrImpl::getValue(void)
	{
		return pimplOuter->getNodeValue();
	}

	void AttrImpl::setValue(const std::string& value)
	{
		pimplOuter->setNodeValue(value);
	}

	Element* AttrImpl::getOwnerElement(void)
	{
		return reinterpret_cast<Element*>(pimplOuter->getParentNode());
	}
}