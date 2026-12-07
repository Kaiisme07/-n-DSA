#include <iostream>
using namespace std;
#include "khai_bao_ham.h"
#include "a.Them_Xoa_HieuChinh_VatTu.h"
#include "b.in_ds_vattu.h"



int main(){
	int lc;
	do{
		cout <<"===============Menu===========" << endl;
		cout <<"1. Nhap vat tu" << endl;
		cout <<"2. in danh sach vat tu" << endl;
		cout <<"3. nhap nham vien" << endl;
		cout <<"4. in danh sach nhan vien" << endl;
		cout <<"5. lap hoa don" << endl;
		cout << "6. in hoa don" << endl;
		cout << "7.thong ke hoa don"<<endl;
		cout << "8. in 10 vat tu doanh thu cao nhat"<<endl;
		cout << "9. thong ke doanh thu theo nam"<<endl;
		cout <<"==============================" << endl;
		
		cout << "Nhap lua chon cua ban: ";
		cin >> lc;
		cout << endl << endl;

		switch(lc){
			case 1:
			cout <<"================== NHAP VAT TU ==================" << endl;
			int c;
			do{
				cout << "1. them vat tu " << endl;
				cout << "2. xoa vat tu " << endl;
				cout << "3. hieu chinh vat tu " << endl;
				cout << "0. THOAT! " << endl << endl;
				cout << " Nhap lua chon cua ban: "; cin >> c; cin.ignore();
					switch(c){
						case 1:{
							int pass = 0;
							char ma[11];

							do{
							cout <<"Nhap ma vat tu muon them: ";
							cin.getline(ma, 11);
							chuanhoama(ma);

							if (kiemtrama(ma)){
								pass = 1;
							}
							
							if(pass == 0){
								cout << "Du lieu khong hop le! Vui long nhap lai!" << endl;
							}

						}while (pass == 0);

							themvattu(root, ma);
							break;}

						case 2:{
							char ma[11];
							cout <<"Nhap ma vat tu muon xoa: ";
							cin.getline(ma, 11); chuanhoama(ma);
							
							xoavattu(root, ma);
							break;}
						case 3:
							char ma[11];
							int a;
							cout <<"Nhap ma vat tu muon hieu chinh: "; 
							cin.getline(ma, 11);
							chuanhoama(ma);
							cout << endl;
							cout << "================" << endl;
							cout << "1. sua ma vat tu" << endl;
							cout << "2. sua ten vat tu" << endl;
							cout << "3. sua don vi tinh vat tu" << endl;
							cout << "================" << endl;
							cout << "Ban muon sua gi?"; cin >> a; 
							HieuChinhVatTu(root, ma, a);
							break;	

						default:

							break;
						}
			}while(c != 0);
			break;

			case 2:{
				cout <<"================== IN DANH SACH VAT TU ==================" << endl;
				inds_vattu(root);
				break;}

			case 3:

				break;

			case 4:

				break;

			case 5:

				break;

			case 6:

				break;

			case 7:

				break;
			
			case 8:

				break;
			
			case 9:

				break;

			default:								
			cout << "Lua chon k hop le!" << endl;
				break;

			case 0:
				cout << "Thoat!";
				break;
		}	

	}while(lc != 0);
	return 0;
}
