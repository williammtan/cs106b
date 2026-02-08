bool filenameMatches(string filename, string pattern) {
	if(pattern.size() == 0) {
		if(filename.size() == 0) {
			return true;
		} else {
			return false;
		}
	}

	if(pattern[0] == '?') {
		if(filename == "") return false;
		return filenameMatches(filename.substr(1), pattern.substr(1));
	}
	if(pattern[0] == '*') {
		if(filename == "") return true;
		return filenameMatches(filename.substr(1), pattern.substr(1)) || filenameMatches(filename.substr(1), pattern);
	}
	// else pattern[0] is any other letter
	if(filename == "") return false;
	if(pattern[0] == filename[0]) {
		return filenameMatches(filename.substr(1), pattern.substr(1));
	} else {
		return false;
	}
}