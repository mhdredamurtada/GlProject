#include "PathUtils.h"
#include <filesystem>

namespace fs = std::filesystem;

namespace PathUtils
{
	std::string ResolveAssetPath(const std::string& relativePath, int maxParentLevels)
	{
		fs::path target(relativePath);

		// إذا كان المسار مطلقاً بالفعل نُرجعه كما هو بعد التطبيع
		if (target.is_absolute())
		{
			std::error_code ec;
			fs::path canonicalPath = fs::weakly_canonical(target, ec);
			return ec ? target.lexically_normal().string() : canonicalPath.string();
		}

		std::error_code ec;
		fs::path baseDir = fs::current_path(ec);
		if (ec)
			return relativePath;

		// البحث في مجلد التشغيل الحالي ثم الصعود للمجلدات الأعلى (مفيد عند التشغيل من build/ أو bin/)
		fs::path probeDir = baseDir;
		for (int level = 0; level <= maxParentLevels; ++level)
		{
			fs::path candidate = probeDir / target;
			if (fs::exists(candidate, ec) && !ec)
			{
				fs::path canonicalCandidate = fs::weakly_canonical(candidate, ec);
				return ec ? candidate.lexically_normal().string() : canonicalCandidate.string();
			}

			if (!probeDir.has_parent_path())
				break;

			fs::path parent = probeDir.parent_path();
			if (parent == probeDir)
				break;

			probeDir = parent;
		}

		// قيمة احتياطية مطلقة حتى لو كان الملف سيُنشأ لاحقاً
		fs::path fallback = baseDir / target;
		fs::path canonicalFallback = fs::weakly_canonical(fallback, ec);
		return ec ? fallback.lexically_normal().string() : canonicalFallback.string();
	}
}