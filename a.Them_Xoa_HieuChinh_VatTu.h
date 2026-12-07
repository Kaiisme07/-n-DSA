#include<string>
#include <sstream>
//======================== Them Vat Tu========================//
VAT_TU *nhapvattu(char ma[]){
	VAT_TU *tmp = new VAT_TU; // táº¡o node váº­t tÆ° táº¡m thá»i

	
	int i = 0;
	for(i; ma[i] != '\0'; i++){
		tmp->info.mavt[i] = ma[i];
	}
		tmp->info.mavt[i] = '\0';
	

	int rong;	
	do{
	rong = 1;
	cout <<"Nhap ten vat tu: ";
	string s; getline(cin , s);

	for(int i = 0; s[i] != '\0'; i++){
		if(s[i] != ' '){
			rong = 0;
			break;
		}
	}

	if(rong == 1){
		cout << "Ten vat tu khong duoc de trong! Vui long nhap lai!" << endl;
	}
	else if(rong == 0){
		tmp->info.tenvt = s;
	}
	} while(rong == 1);

	do{
		rong = 1;
	cout <<"Nhap don vi tinh: ";
	string s;
	getline(cin, s);
	for(int i = 0; s[i] != '\0'; i++){
		if(s[i] != ' '){
			rong = 0;
			break;
		}
	}
	if(rong == 1){
		cout << "Don vi tinh khong duoc de trong! Vui long nhap lai!" << endl;
	}
else if(rong == 0){
	tmp->info.dvt = s;
}
	}while(rong == 1);
	

	do{
	rong = 0;
	cout <<"Nhap so luong ton (nummber only): ";
	float n; cin >> n;
	cin.ignore();
	cout << endl;
	// Ä‘Ãºng kÃ­ tá»± 0 tá»›i 9
	
	stringstream ss;
	ss << n;
	string s = ss.str();
	
	
	
	for(int i = 0; s[i] != '\0'; i++){
		 if(s[i] == '.'){
			continue;
		}
		if(s[i] < '0' || s[i] > '9'){
			rong = 1;
			break;
		}	
	}

	if(rong == 1){
		cout << "Du lieu nhap khong hop le! Vui long nhap lai!" << endl;
	}

	else if(rong == 0){
		tmp->info.soluongton = n;
	}

	 } while (rong == 1);
	
	return tmp;
}

void chuanhoama(char ma[]){
	int j = 0;
	for(int i = 0; ma[i] != '\0'; i++){
		if( (ma[i] >= 'A' && ma[i] <= 'Z') || (ma[i] >= 'a' && ma[i] <= 'z')){
			if(ma[i] >= 'a' && ma[i] <= 'z'){
				ma[i] -= 32;
			}	
			ma[j] = ma[i];
			j++;
		}
	} ma[j] = '\0';
}

	 
bool kiemtrama(char ma[]){
	int i = 0;
	if(ma[i] == '\0') return false;
	while(ma[i] != '\0'){
		if(ma[i] == ' '){
			return false;
		}
		i++;
	}
	return true;
}

int sosanhma(VAT_TU *root, char ma[]){
	int i = 0;
		while(ma[i] == root->info.mavt[i] && ma[i] != '\0' && root->info.mavt[i] != '\0'){
			i++;
		}
	if(ma[i] > root->info.mavt[i]){
		return 1;
	}
	else if(ma[i] < root->info.mavt[i]){
		return 0;
	}
	else{
		return 2;
	}
}


void themvattu(VAT_TU *&root, char ma[]){	
	if(root == NULL){ 	// khong co vat tu nao
		root = nhapvattu(ma);
	}
	
	else{	// co ton tai vat tu
	int check = sosanhma(root, ma);
		if(check == 2){
			cout << "Ma bi trung !" << endl << endl; 
			return;
		}
		else if(check == 1){
			themvattu(root->pright, ma);
		}
		else{
			themvattu(root->pleft, ma);
		}
	}	
}



//======================== Xoa Vat Tu ========================//
VAT_TU *timminvattu(VAT_TU *root){
	if (root == NULL) return NULL;
	
	else if(root->pleft == NULL){
		return root;
	}
	
	else {
		return timminvattu(root->pleft);
	}
}


void xoavattu(VAT_TU *&root, char ma[]){
	
	if(root == NULL) return;
	
	else{
		int check = sosanhma(root, ma);
	
		if(check == 1){
			xoavattu(root->pright, ma);
		}
	
		else if(check == 0){
			xoavattu(root->pleft, ma);
		}
		
		else{ // tim duoc node can xoa	
			if (root->pleft != NULL && root->pright != NULL){ // node 2 con
				VAT_TU *X = timminvattu(root->pright);
				root->info = X->info;
				xoavattu(root->pright, X->info.mavt);	
		}
		
			else{
				VAT_TU *X = root;
					if(root->pleft != NULL){
						root = root->pleft;
					}
					else {
						root = root->pright;
					}
				delete X;
			}	
		}
	}
}
	

	
//================= HIEU CHINH =====================

VAT_TU *TimVT(VAT_TU *root, char ma[]){
	if (root == NULL) return NULL;
	int check = sosanhma(root, ma);
		if(check == 1){
			return TimVT(root->pright, ma);
		}
	
		else if(check == 0){
			return 	TimVT(root->pleft, ma);
		}
		
		else{
			return root;
		}	
}

void chenvattu(VAT_TU *&root, VAT_TU *x){
	if(root == NULL){
		root = x;
		return;
	}
	int check = sosanhma(root, x->info.mavt);
		if(check == 1){
			chenvattu(root->pright, x);
		}
		else if (check == 0){
			chenvattu(root->pleft , x);
		}
	}


bool kiemtratrung(VAT_TU *root, char ma[], VAT_TU *oldnode){
	if(root == NULL) return 0;
	else if(root == oldnode){
		return kiemtratrung(root->pright,ma, oldnode) || kiemtratrung(root->pleft,ma, oldnode);
		}
		
	else{
		int check = sosanhma(root, ma);
		if(check == 1){
			return kiemtratrung(root->pright,ma, oldnode);
		}
		else if(check == 0){
			return kiemtratrung(root->pleft,ma, oldnode);
		}
		else{
			return 1;
		}
	}	
}


void HieuChinhVatTu(VAT_TU *& root, char ma[], char mamoi[]){
	if(root == NULL) return;
	else{
		VAT_TU *oldnode = TimVT(root, ma);
		if(kiemtratrung(root, mamoi, oldnode)){
			cout << "Ma bi trung!" << endl; 
			return;
		}
		
		
		else{
			VAT_TU *newnode = new VAT_TU;
			int i = 0;
				while(mamoi[i] != '\0'){
					newnode->info.mavt[i] = mamoi[i];
					i++;
				}
				newnode->info.mavt[i] = '\0';
		
			
			newnode->info.tenvt = oldnode->info.tenvt;
			newnode->info.dvt = oldnode->info.dvt;
			newnode->info.soluongton = oldnode->info.soluongton;
			
		xoavattu(root, ma);
		
		chenvattu(root ,newnode);
	}
}
}
//nhap mamoi -> ko trung -> tao 1 node moi -> sao chep mamoi vao node moi -> tim node cu 
//-> sao chep tenvt, dvt, slt cua node cu vao nodemoi 
//	-> xoa node cu -> them node moi vao cay -> done!

void HieuChinhVatTu(VAT_TU *&root, char ma[], int c){
	if(root == NULL) {
		cout <<"Ma khong ton tai!" << endl;
		return;
	}
	
	else{ 
		if (c == 0){
			cout <<"Thoat !" << endl;
			return;
		}
		
		else if (c == 1){
			
			if(TimVT(root, ma) == NULL){
			cout << "Ma khong ton tai!" << endl;
			return;}
			
			char mamoi[11]; cout <<"Nhap ma moi: "; 
			cin.ignore();
			cin.getline(mamoi, 11);
			chuanhoama(mamoi); kiemtrama(mamoi);
			
			HieuChinhVatTu(root, ma, mamoi);
		}
		
		else if(c == 2 || c == 3){
			int check = sosanhma(root, ma);
			
			if(check == 1){
				HieuChinhVatTu(root->pright, ma, c);
			}
	
			else if(check == 0){
				HieuChinhVatTu(root->pleft, ma, c);
			}
			
			else {
				if (c == 2){
					cout <<"Nhap ten vat tu moi: ";
					cin.ignore();
					getline(cin, root->info.tenvt);	
				}
				
				else{
					cout <<"Nhap don vi tinh moi: ";
					cin.ignore();
					getline(cin, root->info.dvt);
				}
				
			}
		}
	
		
		else{
			cout <<"Lua chon khong ton tai!" << endl;
			return;
		}
	}
}
