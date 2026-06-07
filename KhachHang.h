#ifndef KHACHHANG_H
#define KHACHHANG_H

#include <iostream>
#include <string>
#include <algorithm>

// Lớp cơ sở trừu tượng
class KhachHang {
protected:
    std::string tenKhachHang;
    int soLuong;
    double donGia;
public:
    KhachHang();
    virtual ~KhachHang();

    virtual void docFile(std::istream& in);
    virtual double tinhTien() const = 0; // Hàm thuần ảo
    std::string getTen() const;
};

// Khách hàng Loại A
class KhachHangA : public KhachHang {
public:
    double tinhTien() const override;
};

// Khách hàng Loại B
class KhachHangB : public KhachHang {
private:
    int soNamThanThiet;
public:
    void docFile(std::istream& in) override;
    double tinhTien() const override;
};

// Khách hàng Loại C
class KhachHangC : public KhachHang {
public:
    double tinhTien() const override;
};

#endif // KHACHHANG_H
