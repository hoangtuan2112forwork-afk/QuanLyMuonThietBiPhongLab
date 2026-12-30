#ifndef THIETBI_CAUNOI_H
#define THIETBI_CAUNOI_H

// file nối tạm: lớp ThietBi thật do TV1 viết, hiện đang nằm ở src/Menu/ThietBi.h.
// khi TV1 chuyển ThietBi.h về thư mục này thì chép đè lên file này.
#include "../Menu/ThietBi.h"

// bản của TV1 đặt enum TinhTrang bên trong class, còn sơ đồ để ở ngoài.
// dòng này giúp viết được TinhTrang::SanSang đúng như sơ đồ.
using TinhTrang = ThietBi::TinhTrang;

#endif
