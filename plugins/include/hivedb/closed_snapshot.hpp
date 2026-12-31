// Copyright (c) 2026 QuanuX
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <hivedb/reader.hpp>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#define HIVEDB_PLUGINS_UNDEF_NOMINMAX
#endif
#include <windows.h>
#ifdef HIVEDB_PLUGINS_UNDEF_NOMINMAX
#undef NOMINMAX
#undef HIVEDB_PLUGINS_UNDEF_NOMINMAX
#endif
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace hivedb::plugins {
// The released 0.1.0 reader exposes exact *buffer* decoding. Read and
// verify the entire bounded image under one shared lock on one open file.
inline Snapshot open_closed_snapshot(const std::filesystem::path &path,
                                     const OpenOptions &opts = {}) {
  const auto &name = path.native();
  if (!path.has_filename() || name.find(std::filesystem::path::value_type{}) != name.npos)
    throw Error(Errc::invalid_input, "invalid file path");
#ifdef _WIN32
  if ((name.size() >= 2 && name.find_first_not_of(L"\\/") >= 2) ||
      path.relative_path().native().find(L':') != name.npos || name.back() == L' ' ||
      name.back() == L'.')
    throw Error(Errc::invalid_input, "invalid Windows file path");
  const HANDLE file = ::CreateFileW(path.c_str(), GENERIC_READ,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                    OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
  if (file == INVALID_HANDLE_VALUE)
    throw Error(::GetLastError() == ERROR_SHARING_VIOLATION ? Errc::busy : Errc::io,
                "cannot open file");
  struct Guard {
    HANDLE handle;
    ~Guard() { ::CloseHandle(handle); }
  } guard{file};
  OVERLAPPED op{};
  if (!::LockFileEx(file, LOCKFILE_FAIL_IMMEDIATELY, 0, MAXDWORD, MAXDWORD, &op))
    throw Error(::GetLastError() == ERROR_LOCK_VIOLATION ? Errc::busy : Errc::io,
                "file lock failed");
  BY_HANDLE_FILE_INFORMATION info{};
  if (::GetFileType(file) != FILE_TYPE_DISK || !::GetFileInformationByHandle(file, &info) ||
      (info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)))
    throw Error(Errc::io, "expected regular file");
  const auto size = (std::uint64_t{info.nFileSizeHigh} << 32) | info.nFileSizeLow;
#else
  const int file = ::open(path.c_str(), O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC | O_NOCTTY);
  if (file < 0)
    throw Error(Errc::io, "cannot open file");
  struct Guard {
    int fd;
    ~Guard() { ::close(fd); }
  } guard{file};
  while (::flock(file, LOCK_SH | LOCK_NB) != 0) {
    if (errno != EINTR)
      throw Error(errno == EWOULDBLOCK ? Errc::busy : Errc::io, "file lock failed");
  }
  struct stat info{};
  if (::fstat(file, &info) != 0 || !S_ISREG(info.st_mode) || info.st_size < 0)
    throw Error(Errc::io, "expected regular file");
  const auto size = static_cast<std::uint64_t>(info.st_size);
#endif
  std::vector<std::uint8_t> image;
  if (size > opts.limits.max_bytes || size > image.max_size())
    throw Error(Errc::capacity, "file byte limit");
  image.resize(static_cast<std::size_t>(size));
  for (std::size_t at = 0; at < image.size();) {
    const auto chunk = (std::min)(image.size() - at, std::size_t{1} << 20);
#ifdef _WIN32
    DWORD n = 0;
    if (!::ReadFile(file, image.data() + at, static_cast<DWORD>(chunk), &n, nullptr) || !n)
      throw Error(Errc::io, "short or failed file read");
#else
    const auto n = ::pread(file, image.data() + at, chunk, static_cast<off_t>(at));
    if (n < 0 && errno == EINTR)
      continue;
    if (n <= 0)
      throw Error(Errc::io, "short or failed file read");
#endif
    at += static_cast<std::size_t>(n);
  }
  auto snapshot = decode_exact(image, opts);
  if (snapshot.degraded())
    throw Error(Errc::corrupt, "degraded closed snapshot");
  return snapshot;
}

} // namespace hivedb::plugins
