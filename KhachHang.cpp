#include "KhachHang.h"

// --- Lớp KhachHang (Cơ sở) ---
KhachHang::KhachHang() : soLuong(0), donGia(0.0) {}
KhachHang::~KhachHang() {}

void KhachHang::docFile(std::istream& in) {
    in >> std::ws; // Xóa khoảng trắng thừa / xuống dòng
    std::getline(in, tenKhachHang);
    in >> soLuong >> donGia;
}

std::string KhachHang::getTen() const {
    return tenKhachHang;
}

// --- Lớp KhachHangA ---
double KhachHangA::tinhTien() const {
    double revenue = soLuong * donGia;
    return revenue + (revenue * 0.10); // + 10% VAT
}

// --- Lớp KhachHangB ---
void KhachHangB::docFile(std::istream& in) {
    KhachHang::docFile(in);
    in >> soNamThanThiet;
}

double KhachHangB::tinhTien() const {
    double revenue = soLuong * donGia;
    // Phần trăm khuyến mãi = MAX(soNam * 5%, 50%) -> Chuyển sang dạng thập phân hệ số thực
    double phanTramKhuyenMai = std::max(soNamThanThiet * 0.05, 0.50);
    double tienSauGiam = revenue * (1.0 - phanTramKhuyenMai);
    return tienSauGiam + (tienSauGiam * 0.10); // + 10% VAT
}

// --- Lớp KhachHangC ---
double KhachHangC::tinhTien() const {
    double revenue = soLuong * donGia;
    double tienSauGiam = revenue * 0.50; // Giảm 50%
    return tienSauGiam + (tienSauGiam * 0.10); // + 10% VAT
}
