void breakSentence(Lexicon &lex, string str) {
	breakSentence(lex, str, 0, "");
}

// breakSentence(lex, "subvertexitingot", 0, [], [])
// sub

void breakSentence(Lexicon &lex, string str, string s) {
	for(int i=0;i<str.size();i++) {
		string word = str.substr(0, i+1);
		if(lex.contains(word)) {
			if(i == str.size()-1) {
				cout << s+word << endl;
			} else {
				breakSentence(lex, str.substr(i+1), s+word+" ");
			}
		}
	}
}