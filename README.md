# PQ-Conn
PQ-Conn, short for Post Quantum Connect
This is a Post-Quantum Secure Messaging System prototype being developed as a university project

## Dependencies
```
asio:x64-linux 1.38.2
benchmark:x64-linux 1.10.0
gtest:x64-linux 1.18.0
nlohmann-json:x64-linux 3.12.0#2
openssl:x64-linux 3.5.10
vcpkg-cmake-config:x64-linux 2026-07-21          
vcpkg-cmake-get-vars:x64-linux 2026-12-18          
vcpkg-cmake:x64-linux 2026-12-15
```

## Build
Linux
```
./build.sh              # Configure and build Debug
./build.sh --test       # Build Debug and run tests
./build.sh --help       # Show usage help
```
Windows
```
.\build.bat
```

## References
- [ML-KEM-768 (Module-Lattice-Based Key-Encapsulation Mechanism Standard)](https://csrc.nist.gov/pubs/fips/203/final)
- [ML-DSA-65 (Module-Lattice-Based Digital Signature Standard)](https://csrc.nist.gov/pubs/fips/204/final)
- [AES-256-GCM (AES-256 Galois/Counter Mode)](https://csrc.nist.gov/pubs/sp/800/38/d/final)
- [HKDF-SHA-256 (HMAC-based Extract-and-Expand Key Derivation Function)](https://www.rfc-editor.org/info/rfc5869/)
- [OpenSSL](https://www.openssl.org/)
- [Asio C++ Library](https://think-async.com/Asio/)
- [nlohmann/json](https://github.com/nlohmann/json)
- [GoogleTest](https://google.github.io/googletest/)

## License
This project is licensed under the GNU Public License version 3, a copy of it has been provided in the source repository.
