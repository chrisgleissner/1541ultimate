# Checks the fork's customizations: the request rewrite, and that every hook in an
# upstream file is still in place after a merge.
CXX ?= g++

.PHONY: test
test:
	@./hooks_test.sh
	@tmp=$$(mktemp); trap 'rm -f "$$tmp"' EXIT; \
	$(CXX) -std=c++11 -fsanitize=address,undefined -fno-sanitize-recover=all \
	search_headers_test.cc -o "$$tmp" && "$$tmp"
