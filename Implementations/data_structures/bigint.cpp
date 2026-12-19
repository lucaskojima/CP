struct bigint {
  vector<int> a;

  bigint(long long x = 0) {
    do {
      a.push_back(x % 10);
      x /= 10;
    } while (x);
  }
  bigint(string s) {
    reverse(s.begin(), s.end());
    for (char c : s)
      a.push_back(c - '0');
    trim();
  }
  void trim() {
    while (sz(a) > 1 && a.back() == 0)
      a.pop_back();
  }
  bool operator<(const bigint &b) const {
    if (sz(a) != sz(b.a))
      return sz(a) < sz(b.a);
    for (int i = sz(a) - 1; i >= 0; i--)
      if (a[i] != b.a[i])
        return a[i] < b.a[i];
    return false;
  }
  bool operator==(const bigint &b) const {
    return a == b.a;
  }
  bigint operator+(const bigint &b) const {
    bigint c;
    c.a.clear();

    int carry = 0;
    for (int i = 0; i < max(sz(a), sz(b.a)) || carry; i++) {
      int x = carry;
      if (i < sz(a)) x += a[i];
      if (i < sz(b.a)) x += b.a[i];
      c.a.push_back(x % 10);
      carry = x / 10;
    }
    return c;
  }
  bigint operator-(const bigint &b) const {
    assert(!(*this < b));

    bigint c = *this;
    int borrow = 0;
    for (int i = 0; i < sz(a); i++) {
      int x = a[i] - borrow;
      if (i < sz(b.a)) x -= b.a[i];

      borrow = (x < 0);
      c.a[i] = x + 10 * borrow;
    }
    c.trim();
    return c;
  }
  bigint operator*(const bigint &b) const {
    bigint c;
    c.a.resize(sz(a) + sz(b.a));

    for (int i = 0; i < sz(a); i++) {
      int carry = 0;
      for (int j = 0; j < sz(b.a); j++) {
        int x = c.a[i + j] + a[i] * b.a[j] + carry;
        c.a[i + j] = x % 10;
        carry = x / 10;
      }
      c.a[i + sz(b.a)] = carry;
    }
    c.trim();
    return c;
  }
  bigint &operator+=(const bigint &b) { return *this = *this + b; }
  bigint &operator-=(const bigint &b) { return *this = *this - b; }
  bigint &operator*=(const bigint &b) { return *this = *this * b; }
  friend ostream &operator<<(ostream &out, const bigint &x) {
    for (int i = sz(x.a) - 1; i >= 0; i--)
      cout << x.a[i];
    return out;
  }
  friend istream &operator>>(istream &in, bigint &x) {
    string s;
    if (in >> s) x = bigint(x);
    return in;
  }
};
