#include "ben_common.hpp"

ben::String patching__detect_format(const ben::Array<int64_t>& hdr) {
  BEN_TRACE_FN("patching__detect_format", "src/patching.ben", 6);
  BEN_TRACE_LINE(7);
  if (((((((__ben_field_or_len(hdr) >= static_cast<int64_t>(5LL)) && (ben::get_idx<0>(hdr) == static_cast<int64_t>(80LL))) && (ben::get_idx<1>(hdr) == static_cast<int64_t>(65LL))) && (ben::get_idx<2>(hdr) == static_cast<int64_t>(84LL))) && (ben::get_idx<3>(hdr) == static_cast<int64_t>(67LL))) && (ben::get_idx<4>(hdr) == static_cast<int64_t>(72LL)))) {
    return ben::String("IPS");
  }
  BEN_TRACE_LINE(9);
  if (((((((__ben_field_or_len(hdr) >= static_cast<int64_t>(5LL)) && (ben::get_idx<0>(hdr) == static_cast<int64_t>(73LL))) && (ben::get_idx<1>(hdr) == static_cast<int64_t>(80LL))) && (ben::get_idx<2>(hdr) == static_cast<int64_t>(83LL))) && (ben::get_idx<3>(hdr) == static_cast<int64_t>(51LL))) && (ben::get_idx<4>(hdr) == static_cast<int64_t>(50LL)))) {
    return ben::String("IPS32");
  }
  BEN_TRACE_LINE(11);
  if ((((((__ben_field_or_len(hdr) >= static_cast<int64_t>(4LL)) && (ben::get_idx<0>(hdr) == static_cast<int64_t>(66LL))) && (ben::get_idx<1>(hdr) == static_cast<int64_t>(80LL))) && (ben::get_idx<2>(hdr) == static_cast<int64_t>(83LL))) && (ben::get_idx<3>(hdr) == static_cast<int64_t>(49LL)))) {
    return ben::String("BPS");
  }
  BEN_TRACE_LINE(13);
  if ((((((__ben_field_or_len(hdr) >= static_cast<int64_t>(4LL)) && (ben::get_idx<0>(hdr) == static_cast<int64_t>(85LL))) && (ben::get_idx<1>(hdr) == static_cast<int64_t>(80LL))) && (ben::get_idx<2>(hdr) == static_cast<int64_t>(83LL))) && (ben::get_idx<3>(hdr) == static_cast<int64_t>(49LL)))) {
    return ben::String("UPS");
  }
  BEN_TRACE_LINE(15);
  if ((((((__ben_field_or_len(hdr) >= static_cast<int64_t>(4LL)) && (ben::get_idx<0>(hdr) == static_cast<int64_t>(214LL))) && (ben::get_idx<1>(hdr) == static_cast<int64_t>(195LL))) && (ben::get_idx<2>(hdr) == static_cast<int64_t>(196LL))) && (ben::get_idx<3>(hdr) == static_cast<int64_t>(0LL)))) {
    return ben::String("xdelta");
  }
  BEN_TRACE_LINE(17);
  return ben::String("unknown");
}

ben::Array<int64_t> patching__read_bytes(const ben::String& path, int64_t max_len) {
  BEN_TRACE_FN("patching__read_bytes", "src/patching.ben", 19);
  BEN_TRACE_LINE(20);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(21);
  if ((!fs__path_exists(path))) {
    return out;
  }
  BEN_TRACE_LINE(23);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(h, ben::String("open"));
    auto fn_lseek = ben::ffi_dlsym(h, ben::String("lseek"));
    auto fn_read = ben::ffi_dlsym(h, ben::String("read"));
    auto fn_close = ben::ffi_dlsym(h, ben::String("close"));
    if (((((fn_open != static_cast<int64_t>(0LL)) && (fn_lseek != static_cast<int64_t>(0LL))) && (fn_read != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      auto fd = (ben::ffi_call2(fn_open, ben::ffi_cstr(path), static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL));
      if ((fd < static_cast<int64_t>(2147483648LL))) {
        auto sz = ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
        (void)(ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
        if (((sz > static_cast<int64_t>(0LL)) && (sz <= max_len))) {
          auto buf = ben::ffi_alloc(sz);
          if ((buf != static_cast<int64_t>(0LL))) {
            int64_t off = static_cast<int64_t>(0LL);
            while ((off < sz)) {
              auto n = ben::ffi_call3(fn_read, fd, (buf + off), (sz - off));
              if ((n <= static_cast<int64_t>(0LL))) {
                break;
              }
              off += n;
            }
            int64_t i = static_cast<int64_t>(0LL);
            while ((i < off)) {
              out.push_back(ben::ffi_read_u8(buf, i));
              i += static_cast<int64_t>(1LL);
            }
            ben::ffi_free(buf);
          }
        }
        (void)(ben::ffi_call1(fn_close, fd));
      }
    }
  }
  BEN_TRACE_LINE(49);
  return out;
}

bool patching__write_bytes(const ben::String& path, const ben::Array<int64_t>& data) {
  BEN_TRACE_FN("patching__write_bytes", "src/patching.ben", 51);
  BEN_TRACE_LINE(52);
  auto pdir = fs__parent_dir(path);
  BEN_TRACE_LINE(53);
  if (((!pdir.empty()) && (pdir != ben::String(".")))) {
    (void)(fs__mkdir_p(pdir));
  }
  BEN_TRACE_LINE(55);
  auto ok = false;
  BEN_TRACE_LINE(56);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(h, ben::String("open"));
    auto fn_write = ben::ffi_dlsym(h, ben::String("write"));
    auto fn_close = ben::ffi_dlsym(h, ben::String("close"));
    if ((((fn_open != static_cast<int64_t>(0LL)) && (fn_write != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      auto fd = (ben::ffi_call3(fn_open, ben::ffi_cstr(path), static_cast<int64_t>(577LL), static_cast<int64_t>(420LL)) & static_cast<int64_t>(4294967295LL));
      if ((fd < static_cast<int64_t>(2147483648LL))) {
        auto sz = __ben_field_or_len(data);
        if ((sz == static_cast<int64_t>(0LL))) {
          ok = true;
        } else {
          auto buf = ben::ffi_alloc(sz);
          if ((buf != static_cast<int64_t>(0LL))) {
            int64_t i = static_cast<int64_t>(0LL);
            while ((i < sz)) {
              ben::ffi_write_u8(buf, i, data[i]);
              i += static_cast<int64_t>(1LL);
            }
            int64_t off = static_cast<int64_t>(0LL);
            ok = true;
            while ((off < sz)) {
              auto n = ben::ffi_call3(fn_write, fd, (buf + off), (sz - off));
              if ((n <= static_cast<int64_t>(0LL))) {
                ok = false;
                break;
              }
              off += n;
            }
            ben::ffi_free(buf);
          }
        }
        (void)(ben::ffi_call1(fn_close, fd));
      }
    }
  }
  BEN_TRACE_LINE(84);
  return ok;
}

ben::String patching__apply_ips_file(const ben::String& src_path, const ben::String& patch_path, const ben::String& out_path) {
  BEN_TRACE_FN("patching__apply_ips_file", "src/patching.ben", 86);
  BEN_TRACE_LINE(87);
  if (fs__path_exists(out_path)) {
    return (ben::String("Output already exists: ") + ben::to_str(out_path));
  }
  BEN_TRACE_LINE(89);
  auto src = patching__read_bytes(src_path, static_cast<int64_t>(67108864LL));
  BEN_TRACE_LINE(90);
  auto pat = patching__read_bytes(patch_path, static_cast<int64_t>(16777216LL));
  BEN_TRACE_LINE(91);
  auto fmt = patching__detect_format(pat);
  BEN_TRACE_LINE(92);
  if ((fmt != ben::String("IPS"))) {
    return (ben::String("Detected ") + ben::to_str(fmt) + ben::String(" patch; ready for non-destructive staging"));
  }
  BEN_TRACE_LINE(94);
  auto out = ben::move(src);
  BEN_TRACE_LINE(95);
  int64_t pos = static_cast<int64_t>(5LL);
  BEN_TRACE_LINE(96);
  while (((pos + static_cast<int64_t>(3LL)) <= __ben_field_or_len(pat))) {
    if ((((pat[pos] == static_cast<int64_t>(69LL)) && (pat[(pos + static_cast<int64_t>(1LL))] == static_cast<int64_t>(79LL))) && (pat[(pos + static_cast<int64_t>(2LL))] == static_cast<int64_t>(70LL)))) {
      break;
    }
    if (((pos + static_cast<int64_t>(5LL)) > __ben_field_or_len(pat))) {
      return ben::String("Truncated IPS header");
    }
    auto off = (((pat[pos] << static_cast<int64_t>(16LL)) | (pat[(pos + static_cast<int64_t>(1LL))] << static_cast<int64_t>(8LL))) | pat[(pos + static_cast<int64_t>(2LL))]);
    auto sz = ((pat[(pos + static_cast<int64_t>(3LL))] << static_cast<int64_t>(8LL)) | pat[(pos + static_cast<int64_t>(4LL))]);
    pos = (pos + static_cast<int64_t>(5LL));
    if ((sz == static_cast<int64_t>(0LL))) {
      if (((pos + static_cast<int64_t>(3LL)) > __ben_field_or_len(pat))) {
        return ben::String("Truncated IPS RLE");
      }
      auto rlen = ((pat[pos] << static_cast<int64_t>(8LL)) | pat[(pos + static_cast<int64_t>(1LL))]);
      auto rval = pat[(pos + static_cast<int64_t>(2LL))];
      pos = (pos + static_cast<int64_t>(3LL));
      while ((__ben_field_or_len(out) < (off + rlen))) {
        out.push_back(static_cast<int64_t>(0LL));
      }
      int64_t j = static_cast<int64_t>(0LL);
      while ((j < rlen)) {
        out.set((off + j), rval);
        j += static_cast<int64_t>(1LL);
      }
    } else {
      if (((pos + sz) > __ben_field_or_len(pat))) {
        return ben::String("Truncated IPS hunk");
      }
      while ((__ben_field_or_len(out) < (off + sz))) {
        out.push_back(static_cast<int64_t>(0LL));
      }
      int64_t j = static_cast<int64_t>(0LL);
      while ((j < sz)) {
        out.set((off + j), pat[(pos + j)]);
        j += static_cast<int64_t>(1LL);
      }
      pos = (pos + sz);
    }
  }
  BEN_TRACE_LINE(126);
  if (patching__write_bytes(out_path, out)) {
    return (ben::String("Patched cleanly via IPS -> ") + ben::to_str(out_path));
  }
  BEN_TRACE_LINE(128);
  return (ben::String("Failed writing ") + ben::to_str(out_path));
}

