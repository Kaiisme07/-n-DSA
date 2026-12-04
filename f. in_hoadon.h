//f/ In hóa don : In hóa don d?a vào s? hóa don do ta nh?p vào : 
//Ngay , Ho ten , Loai , tenvt , soluong, dongia , trigia
//Tong tri gia HD : 

int sosanhchar(char a[], char b[]){
    int i = 0;
    while(a[i] == b[i] && a[i] != '\0'){
        i++;
    }
    if(a[i] > b[i]) return 1;
    else if(a[i] < b[i]) return -1;
    else return 0;
}

string timten_vt(CT_HOADON *ct, VAT_TU *root){
    VAT_TU *p = TimVT(root, ct->info.mavt);
    if(p == NULL) return "Khong tim thay tenvt!";
    else return p->info.tenvt;
}

void in_hoa_don(DS_NV x){
    cout << "Nhap so hoa don: ";
    char so[21];
    cin.getline(so, 21);
        // tìm s? hoá don tuong ?ng t? danh sách nhân viên
    int i = 0;
    while(i < x.i){
        // tim nhan vien thu i co chua sohd can tim!
        HOADON *head = x.ds[i]->dshd;
            while(head != NULL){
                if(sosanhchar(head->info.sohd, so) == 0){
                    cout << "Ngay: "<< head->info.ngaylaphd << endl;
                    cout << "Ho ten: " << x.ds[i]->ho << " " << x.ds[i]->ten << endl;
                    cout << "Loai: " << head->info.loai << endl;
                   

                    CT_HOADON *ct = head->info.dscthd;
                    float tongtrigia = 0;
                    while(ct != NULL){
                     cout << "tenvt: " << timten_vt(ct, root) <<" ";

                    cout << "so luong: " << ct->info.soluong << " ";
                    cout << "don gia: " << ct->info.dongia << " ";
                    float trigia = ct->info.soluong * ct->info.dongia*(100 + ct->info.VAT)/100;
                    cout << "Tri gia: " << trigia << endl; 
                    tongtrigia += trigia;
                    ct = ct->next;
                }
                    
                    cout << "Tong tri gia HD: " << tongtrigia << endl;
                    return;
                }


                head = head->next;
            }
        }
        i++;
}
