#include "NotCopyable.h"

NotCopyable::NotCopyable() : Deprecated(false) {

}

NotCopyable::NotCopyable(NotCopyable&& original) noexcept : Deprecated(false) {
	original.Deprecated = true;
}

NotCopyable& NotCopyable::operator=(NotCopyable&& original) noexcept {
	Deprecated = original.Deprecated;
	original.Deprecated = true;
	return *this;
}

bool NotCopyable::IsDeprecated() const {
	return Deprecated;
}