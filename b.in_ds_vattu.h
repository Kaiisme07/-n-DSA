// ========= In danh sach vat tu ton kho ========= //


//duyet left node right la xog! 
void inds_vattu(VAT_TU *root){
	if (root == NULL) return; 
	inds_vattu(root->pleft);
	cout << root->info.mavt << "        " << root->info.tenvt <<
	"        " << root->info.dvt << "        " 
	<< root->info.soluongton << endl;
	inds_vattu(root->pright);
}

 

