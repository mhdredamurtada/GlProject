#ifndef PATH_UTILS_H
#define PATH_UTILS_H

#include <string>

namespace PathUtils
{
	// يحوّل المسار النسبي إلى مسار مطلق بالبحث من مجلد التشغيل الحالي ثم المجلدات الأعلى
	std::string ResolveAssetPath(const std::string& relativePath, int maxParentLevels = 5);
}

#endif 