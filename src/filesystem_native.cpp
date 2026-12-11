/*
 * This file is part of EasyRPG Player.
 *
 * EasyRPG Player is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * EasyRPG Player is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with EasyRPG Player. If not, see <http://www.gnu.org/licenses/>.
 */

#include "filesystem_native.h"
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <ios>
#include <string>
#include <vector>
#include <fmt/format.h>

#include "filesystem_stream.h"
#include "system.h"
#include "output.h"
#include "platform.h"
#include "utils.h"

#ifdef USE_CUSTOM_FILEBUF
#  include <sys/stat.h>
#  include <fcntl.h>
#endif

NativeFilesystem::NativeFilesystem(std::string base_path, FilesystemView parent_fs) : Filesystem(std::move(base_path), parent_fs) {
}

bool NativeFilesystem::IsFile(std::string_view path) const {
	return Platform::File(ToString(path)).IsFile(false);
}

bool NativeFilesystem::IsDirectory(std::string_view dir, bool follow_symlinks) const {
	return Platform::File(ToString(dir)).IsDirectory(follow_symlinks);
}

bool NativeFilesystem::Exists(std::string_view filename) const {
	return Platform::File(ToString(filename)).Exists();
}

int64_t NativeFilesystem::GetFilesize(std::string_view path) const {
	return Platform::File(ToString(path)).GetSize();
}

std::streambuf* NativeFilesystem::CreateInputStreambuffer(std::string_view path, std::ios_base::openmode mode) const {
#ifdef USE_CUSTOM_FILEBUF
	(void)mode;
	int fd = open(ToString(path).c_str(), O_RDONLY);
	if (fd < 0) {
		return nullptr;
	}

	return new Filesystem_Stream::FdStreamBuf(fd, true);
#else
	auto buf = new std::filebuf();

	buf->open(
#ifdef _MSC_VER
		Utils::ToWideString(path),
#else
		ToString(path),
#endif
		mode);

	if (!buf->is_open()) {
		delete buf;
		return nullptr;
	}

	return buf;
#endif
}

std::streambuf* NativeFilesystem::CreateOutputStreambuffer(std::string_view path, std::ios_base::openmode mode) const {
#ifdef USE_CUSTOM_FILEBUF
	int flags = O_TRUNC;

	if ((mode & std::ios_base::app) == std::ios_base::app) {
		flags = O_APPEND;
	}

	int fd = open(ToString(path).c_str(), O_WRONLY | O_CREAT | flags, S_IRUSR | S_IWUSR);
	if (fd < 0) {
		return nullptr;
	}

	return new Filesystem_Stream::FdStreamBuf(fd, false);
#else
	auto* buf = new std::filebuf();
	buf->open(
#ifdef _MSC_VER
		Utils::ToWideString(path),
#else
		ToString(path),
#endif
		mode);

	if (!buf->is_open()) {
		delete buf;
		return nullptr;
	}

	return buf;
#endif
}

bool NativeFilesystem::GetDirectoryContent(std::string_view path, std::vector<DirectoryTree::Entry>& entries) const {
	std::string p = ToString(path);

	Platform::Directory dir(p);
	if (!dir) {
		Output::Debug("Error opening dir {}: {}", p, ::strerror(errno));
		return false;
	}

#ifdef EP_FS_PROBE_UNLISTED
	// Diagnostics for file systems that do not enumerate all entries
	int non_ascii_entries = 0;
#endif

	for (;;) {
		errno = 0;
		if (!dir.Read()) {
			break;
		}

		const auto& name = dir.GetEntryName();
		Platform::FileType type = dir.GetEntryType();

		if (name == "." || name == "..") {
			continue;
		}

#ifdef EP_FS_PROBE_UNLISTED
		if (!Utils::StringIsAscii(name)) {
			if (non_ascii_entries < 3) {
				Output::Debug("Directory {}: Entry with non-ASCII name: {}", p, name);
			}
			++non_ascii_entries;
		}
#endif

		bool is_directory = false;
		if (type == Platform::FileType::Directory) {
			is_directory = true;
		} else if (type == Platform::FileType::Unknown) {
			is_directory = IsDirectory(name, true);
		}

		entries.emplace_back(
			name,
			is_directory ? DirectoryTree::FileType::Directory : DirectoryTree::FileType::Regular);
	}

#ifdef EP_FS_PROBE_UNLISTED
	// ENOENT signals the regular end of the directory in newlib
	int read_errno = errno;
	if (read_errno != 0 && read_errno != ENOENT) {
		Output::Debug("Directory {}: Enumeration ended with an error after {} entries: {}", p, entries.size(), ::strerror(read_errno));
	}
	Output::Debug("Directory {}: {} entries ({} with non-ASCII name)", p, entries.size(), non_ascii_entries);
#endif

	return true;
}

bool NativeFilesystem::vMakeDirectory(std::string_view path, bool follow_symlinks) const {
	return Platform::File(ToString(path)).MakeDirectory(follow_symlinks);
}

bool NativeFilesystem::IsFeatureSupported(Feature f) const {
	return f == Filesystem::Feature::Write;
}

std::string NativeFilesystem::Describe() const {
	return fmt::format("[Native] {}", GetPath());
}
