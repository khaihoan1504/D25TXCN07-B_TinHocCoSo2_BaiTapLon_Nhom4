#include <stdio.h>
#include <string.h> 

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    char ngaySinh[20];
    char gioiTinh[10];
    char sdt[15];
};

void xoaXuongDong(char str[]) {
    str[strcspn(str, "\n")] = 0;
}

void nhapThongTinSV(struct SinhVien *sv) {
    
    getchar(); 
    
    printf(" - Nhap Ma SV: ");
    fgets(sv->maSV, 20, stdin);
    xoaXuongDong(sv->maSV);

    printf(" - Nhap Ho ten: ");
    fgets(sv->hoTen, 50, stdin);
    xoaXuongDong(sv->hoTen);

    printf(" - Nhap Ngay sinh (dd/mm/yyyy): ");
    fgets(sv->ngaySinh, 20, stdin);
    xoaXuongDong(sv->ngaySinh);

    printf(" - Nhap Gioi tinh: ");
    fgets(sv->gioiTinh, 10, stdin);
    xoaXuongDong(sv->gioiTinh);

    printf(" - Nhap So dien thoai: ");
    fgets(sv->sdt, 15, stdin);
    xoaXuongDong(sv->sdt);
}

void hienThiMenu();
void hienThiDanhSach(struct SinhVien ds[], int soLuong);
void themSinhVien(struct SinhVien ds[], int *soLuong);
void chinhSuaSinhVien(struct SinhVien ds[], int soLuong);
void xoaSinhVien(struct SinhVien ds[], int *soLuong); 
void timKiemSinhVien(struct SinhVien ds[], int soLuong);

int main() {

    struct SinhVien danhSachSV[100];
    
    int soLuong = 0;
    int luaChon;

    do {
        hienThiMenu();
        printf("Vui long nhap lua chon cua ban (1-6): ");
        scanf("%d", &luaChon);

        switch (luaChon) {
            case 1:
                hienThiDanhSach(danhSachSV, soLuong);
                break;
            case 2:
                themSinhVien(danhSachSV, &soLuong);
                break;
            case 3:
                chinhSuaSinhVien(danhSachSV, soLuong);
                break;
            case 4:
                xoaSinhVien(danhSachSV, &soLuong);
                break;
            case 5:
                timKiemSinhVien(danhSachSV, soLuong);
                break;
            case 6:
                printf("\nDa thoat chuong trinh. Cam on da su dung!\n");
                break;
            default:
                printf("\nLua chon khong hop le. Vui long chon lai!\n");
                break;
        }

        if (luaChon != 6) {
            printf("\nNhan Enter de tiep tuc...");
            getchar(); 
            getchar(); 
        }

    } while (luaChon != 6);

    return 0;
}

void hienThiMenu() {

    printf("\n--- CHUONG TRINH QUAN LY SINH VIEN ---\n");
    printf("1. Hien thi danh sach sinh vien (dang bang)\n");
    printf("2. Them moi 1 sinh vien\n");
    printf("3. Chinh sua thong tin cua sinh vien\n");
    printf("4. Xoa 1 sinh vien\n");
    printf("5. Tim kiem sinh vien (theo ten hoac ma)\n");
    printf("6. Thoat\n");
    printf("-----------------------------------------\n");
}

void hienThiDanhSach(struct SinhVien ds[], int soLuong) {
    if (soLuong == 0) {
        printf("\nDanh sach sinh vien trong!\n");
        return;
    }

    printf("\n--- DANH SACH SINH VIEN (%d) ---\n", soLuong);
    printf("+-------+------------+----------------------+---------------+------------+--------------+\n");
    printf("| %-5s | %-10s | %-20s | %-13s | %-10s | %-12s |\n", 
            "STT", "Ma SV", "Ho Ten", "Ngay Sinh", "Gioi Tinh", "So DT");
    printf("+-------+------------+----------------------+---------------+------------+--------------+\n");

    for (int i = 0; i < soLuong; i++) {
        printf("| %-5d | %-10s | %-20s | %-13s | %-10s | %-12s |\n",
                i + 1,
                ds[i].maSV,
                ds[i].hoTen,
                ds[i].ngaySinh,
                ds[i].gioiTinh,
                ds[i].sdt);
    }
    
    printf("+-------+------------+----------------------+---------------+------------+--------------+\n");
}

void themSinhVien(struct SinhVien ds[], int *soLuong) {
    if (*soLuong >= 100) {
        printf("\nDanh sach da day. Khong the them!\n");
        return;
    }

    printf("\n--- THEM MOI SINH VIEN (SV thu %d) ---\n", *soLuong + 1);
    
    nhapThongTinSV(&ds[*soLuong]);
    
    (*soLuong)++;
    
    printf("\nDa them sinh vien thanh cong!\n");
}

void chinhSuaSinhVien(struct SinhVien ds[], int soLuong) {
    char maCanSua[20];
    int timThay = 0;

    if (soLuong == 0) {
        printf("\nDanh sach trong, khong co gi de sua.\n");
        return;
    }

    printf("\n--- CHINH SUA THONG TIN SINH VIEN ---\n");
    getchar();
    
    printf("Nhap Ma SV can chinh sua: ");
    fgets(maCanSua, 20, stdin);
    xoaXuongDong(maCanSua);

    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].maSV, maCanSua) == 0) {
            printf("\nTim thay sinh vien '%s'. Vui long nhap thong tin moi:\n", ds[i].hoTen);
            
            nhapThongTinSV(&ds[i]);
            
            printf("\nDa cap nhat thong tin thanh cong!\n");
            timThay = 1;
            break; 
        }
    }

    if (timThay == 0) {
        printf("\nKhong tim thay sinh vien co ma '%s'.\n", maCanSua);
    }
}

void timKiemSinhVien(struct SinhVien ds[], int soLuong) {
    char tuKhoa[50];
    int timThay = 0;

    if (soLuong == 0) {
        printf("\nDanh sach trong, khong co gi de tim.\n");
        return;
    }

    printf("\n--- TIM KIEM SINH VIEN ---\n");
    getchar(); 
    
    printf("Nhap Ma SV hoac Ten SV can tim: ");
    fgets(tuKhoa, 50, stdin);
    xoaXuongDong(tuKhoa);

    printf("\nCac ket qua tim kiem cho '%s':\n", tuKhoa);
    
    printf("+-------+------------+----------------------+---------------+------------+--------------+\n");
    printf("| %-5s | %-10s | %-20s | %-13s | %-10s | %-12s |\n", 
            "STT", "Ma SV", "Ho Ten", "Ngay Sinh", "Gioi Tinh", "So DT");
    printf("+-------+------------+----------------------+---------------+------------+--------------+\n");
            
    for (int i = 0; i < soLuong; i++) {
    
        if (strcmp(ds[i].maSV, tuKhoa) == 0 || strstr(ds[i].hoTen, tuKhoa) != NULL) {
            
            printf("| %-5d | %-10s | %-20s | %-13s | %-10s | %-12s |\n",
                timThay + 1,
                ds[i].maSV,
                ds[i].hoTen,
                ds[i].ngaySinh,
                ds[i].gioiTinh,
                ds[i].sdt);
            
            timThay++;
        }
    }
    
    if (timThay == 0) {
        printf("| Khong tim thay sinh vien nao khop voi tu khoa '%s'.                          |\n", tuKhoa);
    }
    
    printf("+-------+------------+----------------------+---------------+------------+--------------+\n");
}

void xoaSinhVien(struct SinhVien ds[], int *soLuong) {
    char maCanXoa[20];
    int viTriTimThay = -1; 

    if (*soLuong == 0) {
        printf("\nDanh sach trong, khong co gi de xoa.\n");
        return;
    }

    printf("\n--- XOA SINH VIEN ---\n");
    getchar(); 
    
    printf("Nhap Ma SV can xoa: ");
    fgets(maCanXoa, 20, stdin);
    xoaXuongDong(maCanXoa);

    for (int i = 0; i < *soLuong; i++) {
        if (strcmp(ds[i].maSV, maCanXoa) == 0) {
            viTriTimThay = i; 
            break;           
        }
    }

    if (viTriTimThay != -1) {
    
        for (int i = viTriTimThay; i < *soLuong - 1; i++) {
            ds[i] = ds[i + 1];
        }
        
        (*soLuong)--; 
        
        printf("\nDa xoa sinh vien co ma '%s' thanh cong!\n", maCanXoa);
    } else {
        printf("\nKhong tim thay sinh vien co ma '%s' de xoa.\n", maCanXoa);
    }
}
