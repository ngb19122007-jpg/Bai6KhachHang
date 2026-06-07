#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include "KhachHang.h"

int main() {
    std::ifstream inFile("XYZ.INP");
    std::ofstream outFile("XYZ.OUT");

    if (!inFile || !outFile) {
        std::cerr << "Loi: Khong the mo file!" << std::endl;
        return 1;
    }

    int x = 0, y = 0, z = 0;
    if (!(inFile >> x >> y >> z)) return 0;

    std::vector<KhachHang*> danhSachKH;
    danhSachKH.reserve(x + y + z);

    // 1. Đọc nhóm khách hàng loại A
    for (int i = 0; i < x; ++i) {
        KhachHang* kh = new KhachHangA();
        kh->docFile(inFile);
        danhSachKH.push_back(kh);
    }

    // 2. Đọc nhóm khách hàng loại B
    for (int i = 0; i < y; ++i) {
        KhachHang* kh = new KhachHangB();
        kh->docFile(inFile);
        danhSachKH.push_back(kh);
    }

    // 3. Đọc nhóm khách hàng loại C
    for (int i = 0; i < z; ++i) {
        KhachHang* kh = new KhachHangC();
        kh->docFile(inFile);
        danhSachKH.push_back(kh);
    }

    // Ghi số lượng x y z vào dòng đầu tiên của file OUT
    outFile << x << " " << y << " " << z << "\n";

    // Cấu hình in số thực không bị chuyển sang dạng e+ định dạng cố định
    outFile << std::fixed << std::setprecision(0);

    double tongSoTienCongTyThuDuoc = 0.0;

    // Xuất thông tin từng khách hàng và tính tổng doanh thu
    for (const auto& kh : danhSachKH) {
        double soTienPhaiTra = kh->tinhTien();
        outFile << kh->getTen() << "\n";
        outFile << soTienPhaiTra << "\n";

        tongSoTienCongTyThuDuoc += soTienPhaiTra;
    }

    // Xuất dòng cuối cùng: Tổng số tiền công ty thu được từ tất cả các hóa đơn
    outFile << tongSoTienCongTyThuDuoc;

    // Giải phóng vùng nhớ con trỏ tránh rò rỉ bộ nhớ (Memory Leak)
    for (auto kh : danhSachKH) {
        delete kh;
    }
    danhSachKH.clear();

    inFile.close();
    outFile.close();

    return 0;
}
