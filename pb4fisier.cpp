#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

using namespace std;

enum Tip{lemn,plastic,silicon};

class ServiciiImprimare {
private:
	const int cod;
	int nrExemplare = 0;
	float* costuri = nullptr;
	double dimensiune = 0;
	Tip tip = lemn;

public:
	ServiciiImprimare(int _cod) :cod(_cod) {

	}


	ServiciiImprimare(int _cod, int _nrExemplare, float* _costuri, double _dimensiune, Tip _tip) :cod(_cod) {
		if (_nrExemplare > 0 && _costuri != nullptr) {
			this->nrExemplare = _nrExemplare;
			this->costuri = new float[this->nrExemplare];
			for (int i = 0;i < this->nrExemplare;i++) {
				this->costuri[i] = _costuri[i];
			}
		}
		else
		{
			this->nrExemplare = 0;
			this->costuri = nullptr;
		}
		this->dimensiune = _dimensiune;
		this->tip = _tip;
	}



	ServiciiImprimare(const ServiciiImprimare& s) :cod(s.cod) {
		if (s.nrExemplare > 0 && s.costuri != nullptr) {
			this->nrExemplare = s.nrExemplare;
			this->costuri = new float[this->nrExemplare];
			for (int i = 0;i < this->nrExemplare;i++) {
				this->costuri[i] = s.costuri[i];
			}
		}
		else
		{
			this->nrExemplare = 0;
			this->costuri = nullptr;
		}
		this->dimensiune = s.dimensiune;
		this->tip = s.tip;
	}




	ServiciiImprimare& operator=(const ServiciiImprimare& s) {
		if (this != &s) {
			if (this->costuri != nullptr) {
				delete[] this->costuri;
				this->costuri = nullptr;
			}
			if (s.nrExemplare > 0 && s.costuri != nullptr) {
				this->nrExemplare = s.nrExemplare;
				this->costuri = new float[this->nrExemplare];
				for (int i = 0;i < this->nrExemplare;i++) {
					this->costuri[i] = s.costuri[i];
				}
			}
			else
			{
				this->nrExemplare = 0;
				this->costuri = nullptr;
			}
			this->dimensiune = s.dimensiune;
			this->tip = s.tip;
		}

		return *this;
	}


	float getTip() {
		return this->tip;
	}


	void setDimensiune(double x) {
		if (x > 0) {
			this->dimensiune = x;
		}
	}


	~ServiciiImprimare() {
		if (this->costuri != nullptr) {
			delete[] this->costuri;
			this->costuri = nullptr;
		}
	}


	bool operator<(const ServiciiImprimare& s) {
		if (this->nrExemplare < s.nrExemplare) {
			return true;
		}
		else {
			return false;
		}

	}


	void sortare() {
		for (int i = 0;i < this->nrExemplare;i++) {
			for (int j = 0;j < this->nrExemplare - i - 1;j++) {
				if (this->costuri[j + 1] < this->costuri[j]) {
					swap(this->costuri[j], this->costuri[j + 1]);
				}
			}
		}
	}



	ServiciiImprimare& operator+=(const ServiciiImprimare& s) {
		this->dimensiune += s.dimensiune;
		return *this;
	}




	friend ostream& operator<<(ostream& out, const ServiciiImprimare& s);
};


ostream& operator<<(ostream& out, const ServiciiImprimare& s) {
	out << "\nCod: " << s.cod;
	out << "\nNr. exemplare: " << s.nrExemplare;
	out << "\nCosturi: ";
	for (int i = 0;i < s.nrExemplare;i++) {
		out << s.costuri[i] << " ";
	}
	out << "\nDimensiune: " << s.dimensiune;
	out << "\nTip: " << s.tip << endl;

	return out;
}

int main()
{
	ServiciiImprimare s1(103);
	//cout << s1;

	float v[] = {102,200,156,176};
	ServiciiImprimare s2(103, 4, v, 105.3, lemn);
	//cout << s2;

	float y[] = { 203,500,100,111,230 };
	ServiciiImprimare s3(104, 5, y, 107.7, silicon);
	//cout << s3;

	if (s2 < s3) {
	//	cout << "\nSunt mai multe exemplare in s3" << endl;
	}
	else 
	{
	//	cout << "\nInvers" << endl;
	}


	s2.sortare();
	//cout << s2;
	
	s2 += s3;
	//cout << s2;

	cout << s3.getTip();

	s2.setDimensiune(405.6);
	cout << s2;

	return 0;
}