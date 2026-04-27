#pragma once

#include "DOMException.H"

namespace dom
{
	DOMException::DOMException(DOMExceptionType r, const std::string & d) : reason(r), description(d)
	{
	}
	DOMException::~DOMException()
	{
	}

	DOMExceptionType DOMException::getReason(void)
	{ 
		return reason; 
	}
	const std::string& DOMException::getDescription(void)
	{ 
		return description;
	}
};
