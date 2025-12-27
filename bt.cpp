#include <iostream>
#include <vector>
#include <string>
using namespace std;

class BaseEntity {
private:
    string ma;
    string ten;

public:
    BaseEntity(string ma = "", string ten = "") : ma(ma), ten(ten) {}
    virtual ~BaseEntity() {}
    
    string getMa() const { return ma; }
    void setMa(const string& ma) { this->ma = ma; }
    
    string getTen() const { return ten; }
    void setTen(const string& ten) { this->ten = ten; }
    
    virtual void hienThi() const = 0;
    virtual void nhapThongTin() = 0;
};

class LopHoc : public BaseEntity {
private:
    string chuyenNganh;
    string phanLoai;

public:
    LopHoc(string ma = "", string ten = "", string chuyenNganh = "", string phanLoai = "")
        : BaseEntity(ma, ten), chuyenNganh(chuyenNganh), phanLoai(phanLoai) {}
    
    string getChuyenNganh() const { return chuyenNganh; }
    void setChuyenNganh(const string& cn) { chuyenNganh = cn; }
    
    string getPhanLoai() const { return phanLoai; }
    void setPhanLoai(const string& pl) { phanLoai = pl; }
    
    void hienThi() const {
        cout << "| " << getMa() << "\t| " << getTen() << "\t| " 
             << chuyenNganh << "\t| " << phanLoai << "\t|" << endl;
    }
    
    void nhapThongTin() {
        string ma, ten, cn, pl;
        
        cout << "Nhap ma lop: ";
        cin.ignore();
        getline(cin, ma);
        setMa(ma);
        
        cout << "Nhap ten lop: ";
        getline(cin, ten);
        setTen(ten);
        
        cout << "Nhap chuyen nganh: ";
        getline(cin, cn);
        setChuyenNganh(cn);
        
        cout << "Nhap phan loai (CNTT/Ngoai ngu): ";
        getline(cin, pl);
        setPhanLoai(pl);
    }
};

class SinhVien : public BaseEntity {
private:
    string ngaySinh;
    string email;
    string soDienThoai;

public:
    SinhVien(string ma = "", string ten = "", string ngaySinh = "", 
             string email = "", string sdt = "")
        : BaseEntity(ma, ten), ngaySinh(ngaySinh), email(email), soDienThoai(sdt) {}
    
    string getNgaySinh() const { return ngaySinh; }
    void setNgaySinh(const string& ns) { ngaySinh = ns; }
    
    string getEmail() const { return email; }
    void setEmail(const string& e) { email = e; }
    
    string getSoDienThoai() const { return soDienThoai; }
    void setSoDienThoai(const string& sdt) { soDienThoai = sdt; }
    
    void hienThi() const {
        cout << "| " << getMa() << "\t| " << getTen() << "\t| " 
             << ngaySinh << "\t| " << email << "\t| " << soDienThoai << "\t|" << endl;
    }
    
    void nhapThongTin() {
        string ma, ten, ns, e, sdt;
        
        cout << "Nhap ma sinh vien: ";
        cin.ignore();
        getline(cin, ma);
        setMa(ma);
        
        cout << "Nhap ten sinh vien: ";
        getline(cin, ten);
        setTen(ten);
        
        cout << "Nhap ngay sinh (dd/mm/yyyy): ";
        getline(cin, ns);
        setNgaySinh(ns);
        
        cout << "Nhap email: ";
        getline(cin, e);
        setEmail(e);
        
        cout << "Nhap so dien thoai: ";
        getline(cin, sdt);
        setSoDienThoai(sdt);
    }
};

class IManager {
public:
    virtual ~IManager() {}
    virtual void hienThiDanhSach() const = 0;
    virtual void themMoi() = 0;
    virtual void xoa() = 0;
    virtual void capNhat() = 0;
};

template<typename T>
class BaseManager : public IManager {
protected:
    vector<T*> danhSach;
    string tenDoiTuong;
    
    T* timTheoMa(const string& ma) {
        for (int i = 0; i < danhSach.size(); i++) {
            if (danhSach[i]->getMa() == ma) {
                return danhSach[i];
            }
        }
        return NULL;
    }
    
    virtual void inTieuDe() const = 0;

public:
    BaseManager(const string& tenDoiTuong) : tenDoiTuong(tenDoiTuong) {}
    
    virtual ~BaseManager() {
        for (int i = 0; i < danhSach.size(); i++) {
            delete danhSach[i];
        }
        danhSach.clear();
    }
    
    void hienThiDanhSach() const {
        if (danhSach.empty()) {
            cout << "\nDanh sach " << tenDoiTuong << " trong!" << endl;
            return;
        }
        
        cout << "\n========== DANH SACH " << tenDoiTuong << " ==========" << endl;
        inTieuDe();
        
        for (int i = 0; i < danhSach.size(); i++) {
            danhSach[i]->hienThi();
        }
        
        cout << "Tong so: " << danhSach.size() << " " << tenDoiTuong << endl;
    }
};

class QuanLyLopHoc : public BaseManager<LopHoc> {
protected:
    void inTieuDe() const {
        cout << "| Ma Lop\t| Ten Lop\t| Chuyen Nganh\t| Phan Loai\t|" << endl;
        cout << "------------------------------------------------------------" << endl;
    }

public:
    QuanLyLopHoc() : BaseManager("lop hoc") {}
    
    void themMoi() {
        cout << "\n=== THEM LOP HOC MOI ===" << endl;
        
        LopHoc* lopHoc = new LopHoc();
        lopHoc->nhapThongTin();
        
        if (timTheoMa(lopHoc->getMa()) != NULL) {
            cout << "Ma lop da ton tai!" << endl;
            delete lopHoc;
            return;
        }
        
        danhSach.push_back(lopHoc);
        cout << "Them lop hoc thanh cong!" << endl;
    }
    
    void xoa() {
        if (danhSach.empty()) {
            cout << "\nDanh sach lop hoc trong!" << endl;
            return;
        }
        
        string ma;
        cout << "\nNhap ma lop can xoa: ";
        cin.ignore();
        getline(cin, ma);
        
        LopHoc* lopHoc = timTheoMa(ma);
        
        if (lopHoc != NULL) {
            char xacNhan;
            cout << "Ban co chac muon xoa? (y/n): ";
            cin >> xacNhan;
            
            if (xacNhan == 'y' || xacNhan == 'Y') {
                for (int i = 0; i < danhSach.size(); i++) {
                    if (danhSach[i] == lopHoc) {
                        delete danhSach[i];
                        danhSach.erase(danhSach.begin() + i);
                        break;
                    }
                }
                cout << "Da xoa lop hoc!" << endl;
            } else {
                cout << "Da huy xoa!" << endl;
            }
        } else {
            cout << "Khong tim thay lop hoc!" << endl;
        }
    }
    
    void capNhat() {
        if (danhSach.empty()) {
            cout << "\nDanh sach lop hoc trong!" << endl;
            return;
        }
        
        string ma;
        cout << "\nNhap ma lop can cap nhat: ";
        cin.ignore();
        getline(cin, ma);
        
        LopHoc* lopHoc = timTheoMa(ma);
        
        if (lopHoc != NULL) {
            cout << "\nThong tin hien tai:" << endl;
            lopHoc->hienThi();
            cout << "\nNhap thong tin moi (Enter de giu nguyen):" << endl;
            
            string temp;
            
            cout << "Ten lop [" << lopHoc->getTen() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) lopHoc->setTen(temp);
            
            cout << "Chuyen nganh [" << lopHoc->getChuyenNganh() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) lopHoc->setChuyenNganh(temp);
            
            cout << "Phan loai [" << lopHoc->getPhanLoai() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) lopHoc->setPhanLoai(temp);
            
            cout << "Cap nhat thanh cong!" << endl;
        } else {
            cout << "Khong tim thay lop hoc!" << endl;
        }
    }
};

class QuanLySinhVien : public BaseManager<SinhVien> {
protected:
    void inTieuDe() const {
        cout << "| Ma SV\t\t| Ten SV\t| Ngay Sinh\t| Email\t\t| SDT\t\t|" << endl;
        cout << "------------------------------------------------------------------------" << endl;
    }

public:
    QuanLySinhVien() : BaseManager("sinh vien") {}
    
    void themMoi() {
        cout << "\n=== THEM SINH VIEN MOI ===" << endl;
        
        SinhVien* sinhVien = new SinhVien();
        sinhVien->nhapThongTin();
        
        if (timTheoMa(sinhVien->getMa()) != NULL) {
            cout << "Ma sinh vien da ton tai!" << endl;
            delete sinhVien;
            return;
        }
        
        danhSach.push_back(sinhVien);
        cout << "Them sinh vien thanh cong!" << endl;
    }
    
    void xoa() {
        if (danhSach.empty()) {
            cout << "\nDanh sach sinh vien trong!" << endl;
            return;
        }
        
        string ma;
        cout << "\nNhap ma sinh vien can xoa: ";
        cin.ignore();
        getline(cin, ma);
        
        SinhVien* sinhVien = timTheoMa(ma);
        
        if (sinhVien != NULL) {
            char xacNhan;
            cout << "Ban co chac muon xoa? (y/n): ";
            cin >> xacNhan;
            
            if (xacNhan == 'y' || xacNhan == 'Y') {
                for (int i = 0; i < danhSach.size(); i++) {
                    if (danhSach[i] == sinhVien) {
                        delete danhSach[i];
                        danhSach.erase(danhSach.begin() + i);
                        break;
                    }
                }
                cout << "Da xoa sinh vien!" << endl;
            } else {
                cout << "Da huy xoa!" << endl;
            }
        } else {
            cout << "Khong tim thay sinh vien!" << endl;
        }
    }
    
    void capNhat() {
        if (danhSach.empty()) {
            cout << "\nDanh sach sinh vien trong!" << endl;
            return;
        }
        
        string ma;
        cout << "\nNhap ma sinh vien can cap nhat: ";
        cin.ignore();
        getline(cin, ma);
        
        SinhVien* sinhVien = timTheoMa(ma);
        
        if (sinhVien != NULL) {
            cout << "\nThong tin hien tai:" << endl;
            sinhVien->hienThi();
            cout << "\nNhap thong tin moi (Enter de giu nguyen):" << endl;
            
            string temp;
            
            cout << "Ten [" << sinhVien->getTen() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) sinhVien->setTen(temp);
            
            cout << "Ngay sinh [" << sinhVien->getNgaySinh() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) sinhVien->setNgaySinh(temp);
            
            cout << "Email [" << sinhVien->getEmail() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) sinhVien->setEmail(temp);
            
            cout << "SDT [" << sinhVien->getSoDienThoai() << "]: ";
            getline(cin, temp);
            if (!temp.empty()) sinhVien->setSoDienThoai(temp);
            
            cout << "Cap nhat thanh cong!" << endl;
        } else {
            cout << "Khong tim thay sinh vien!" << endl;
        }
    }
};

class MenuSystem {
private:
    QuanLyLopHoc qlLopHoc;
    QuanLySinhVien qlSinhVien;
    
    void hienThiMenuChinh() {
        cout << "\n========================================" << endl;
        cout << "  HE THONG QUAN LY SINH VIEN" << endl;
        cout << "========================================" << endl;
        cout << "1. Quan ly Lop Hoc" << endl;
        cout << "2. Quan ly Sinh Vien" << endl;
        cout << "0. Thoat" << endl;
        cout << "========================================" << endl;
    }
    
    void hienThiMenuCon(const string& tenModule) {
        cout << "\n--- QUAN LY " << tenModule << " ---" << endl;
        cout << "1. Hien thi danh sach" << endl;
        cout << "2. Them moi" << endl;
        cout << "3. Xoa" << endl;
        cout << "4. Cap nhat" << endl;
        cout << "0. Quay lai" << endl;
        cout << "----------------------------" << endl;
    }
    
    void xuLyMenuCon(IManager& manager, const string& tenModule) {
        int luaChon;
        
        while (true) {
            hienThiMenuCon(tenModule);
            cout << "Chon chuc nang: ";
            cin >> luaChon;
            
            switch (luaChon) {
                case 1:
                    manager.hienThiDanhSach();
                    break;
                case 2:
                    manager.themMoi();
                    break;
                case 3:
                    manager.xoa();
                    break;
                case 4:
                    manager.capNhat();
                    break;
                case 0:
                    return;
                default:
                    cout << "Lua chon khong hop le!" << endl;
            }
            
            cout << "\nNhan Enter de tiep tuc...";
            cin.ignore();
            cin.get();
        }
    }

public:
    void chay() {
        int luaChon;
        
        while (true) {
            hienThiMenuChinh();
            cout << "Chon chuc nang: ";
            cin >> luaChon;
            
            switch (luaChon) {
                case 1:
                    xuLyMenuCon(qlLopHoc, "LOP HOC");
                    break;
                case 2:
                    xuLyMenuCon(qlSinhVien, "SINH VIEN");
                    break;
                case 0:
                    cout << "\nCam on ban da su dung he thong!" << endl;
                    return;
                default:
                    cout << "Lua chon khong hop le!" << endl;
            }
            
            if (luaChon != 0) {
                cout << "\nNhan Enter de tiep tuc...";
                cin.ignore();
                cin.get();
            }
        }
    }
};

int main() {
    MenuSystem app;
    app.chay();
    return 0;
}
