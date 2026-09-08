# Wazuh dependency bundle version used by Wazuh 4.14.7.
#
# Keep these archives aligned with DEPS_VERSION in the upstream src/Makefile.
# They are the same precompiled AArch64 dependencies downloaded by
# `make deps TARGET=agent uname_M=aarch64`, but fetching them through BitBake
# makes the build reproducible, mirrorable and usable with BB_NO_NETWORK.

WAZUH_DEPS_VERSION = "54"
WAZUH_DEPS_ARCH = "aarch64"
WAZUH_DEPS_BASE_URI = "https://packages.wazuh.com/deps/${WAZUH_DEPS_VERSION}/libraries/linux/${WAZUH_DEPS_ARCH}"

WAZUH_EXTERNAL_DEPENDENCIES = " \
    cJSON \
    curl \
    libdb \
    libffi \
    libyaml \
    openssl \
    procps \
    sqlite \
    zlib \
    audit-userspace \
    msgpack \
    bzip2 \
    nlohmann \
    googletest \
    libpcre2 \
    libplist \
    pacman \
    libarchive \
    popt \
    lua \
    rpm \
    rocksdb \
    lzma \
    cpp-httplib \
    benchmark \
    libbpf-bootstrap \
    dbus \
"

SRC_URI += " \
    ${WAZUH_DEPS_BASE_URI}/cJSON.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-cJSON.tar.gz;name=wazuh_cjson \
    ${WAZUH_DEPS_BASE_URI}/curl.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-curl.tar.gz;name=wazuh_curl \
    ${WAZUH_DEPS_BASE_URI}/libdb.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libdb.tar.gz;name=wazuh_libdb \
    ${WAZUH_DEPS_BASE_URI}/libffi.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libffi.tar.gz;name=wazuh_libffi \
    ${WAZUH_DEPS_BASE_URI}/libyaml.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libyaml.tar.gz;name=wazuh_libyaml \
    ${WAZUH_DEPS_BASE_URI}/openssl.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-openssl.tar.gz;name=wazuh_openssl \
    ${WAZUH_DEPS_BASE_URI}/procps.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-procps.tar.gz;name=wazuh_procps \
    ${WAZUH_DEPS_BASE_URI}/sqlite.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-sqlite.tar.gz;name=wazuh_sqlite \
    ${WAZUH_DEPS_BASE_URI}/zlib.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-zlib.tar.gz;name=wazuh_zlib \
    ${WAZUH_DEPS_BASE_URI}/audit-userspace.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-audit-userspace.tar.gz;name=wazuh_audit_userspace \
    ${WAZUH_DEPS_BASE_URI}/msgpack.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-msgpack.tar.gz;name=wazuh_msgpack \
    ${WAZUH_DEPS_BASE_URI}/bzip2.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-bzip2.tar.gz;name=wazuh_bzip2 \
    ${WAZUH_DEPS_BASE_URI}/nlohmann.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-nlohmann.tar.gz;name=wazuh_nlohmann \
    ${WAZUH_DEPS_BASE_URI}/googletest.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-googletest.tar.gz;name=wazuh_googletest \
    ${WAZUH_DEPS_BASE_URI}/libpcre2.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libpcre2.tar.gz;name=wazuh_libpcre2 \
    ${WAZUH_DEPS_BASE_URI}/libplist.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libplist.tar.gz;name=wazuh_libplist \
    ${WAZUH_DEPS_BASE_URI}/pacman.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-pacman.tar.gz;name=wazuh_pacman \
    ${WAZUH_DEPS_BASE_URI}/libarchive.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libarchive.tar.gz;name=wazuh_libarchive \
    ${WAZUH_DEPS_BASE_URI}/popt.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-popt.tar.gz;name=wazuh_popt \
    ${WAZUH_DEPS_BASE_URI}/lua.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-lua.tar.gz;name=wazuh_lua \
    ${WAZUH_DEPS_BASE_URI}/rpm.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-rpm.tar.gz;name=wazuh_rpm \
    ${WAZUH_DEPS_BASE_URI}/rocksdb.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-rocksdb.tar.gz;name=wazuh_rocksdb \
    ${WAZUH_DEPS_BASE_URI}/lzma.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-lzma.tar.gz;name=wazuh_lzma \
    ${WAZUH_DEPS_BASE_URI}/cpp-httplib.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-cpp-httplib.tar.gz;name=wazuh_cpp_httplib \
    ${WAZUH_DEPS_BASE_URI}/benchmark.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-benchmark.tar.gz;name=wazuh_benchmark \
    ${WAZUH_DEPS_BASE_URI}/libbpf-bootstrap.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-libbpf-bootstrap.tar.gz;name=wazuh_libbpf_bootstrap \
    ${WAZUH_DEPS_BASE_URI}/dbus.tar.gz;subdir=${S}/src/external;downloadfilename=wazuh-${WAZUH_DEPS_VERSION}-${WAZUH_DEPS_ARCH}-dbus.tar.gz;name=wazuh_dbus \
    https://github.com/wazuh/wazuh-http-request/tarball/cd50797cfe03c27f3759bdc243fecca6f7535d35;subdir=${S}/src/shared_modules/http-request;striplevel=1;downloadfilename=wazuh-http-request-cd50797cfe03c27f3759bdc243fecca6f7535d35.tar.gz;name=wazuh_http_request \
"

SRC_URI[wazuh_cjson.sha256sum] = "8f0fd761a1577e8509c07733093752d80f9910d095e678519e53eaf796550ac1"
SRC_URI[wazuh_curl.sha256sum] = "514823a4920f2aa023cc96610a44df995f4ff7717fd111138b67b191d01b34df"
SRC_URI[wazuh_libdb.sha256sum] = "20e126646eb9202139c60aecf73a15e070f192370df3642fe7e7af0805c91145"
SRC_URI[wazuh_libffi.sha256sum] = "26512d2d961662646688c20afd20647d92264c4f44f6e47805d879e956247773"
SRC_URI[wazuh_libyaml.sha256sum] = "c5cdb62647c74d27419b6168828e01763dc8c4284900c4a3a2d78e1f43fbb773"
SRC_URI[wazuh_openssl.sha256sum] = "998798af5e72491160c29d9623a3456545fbc4db926a34759e9a2f246655d93e"
SRC_URI[wazuh_procps.sha256sum] = "30607ec6440dddac93ca9d45e93097fe0be2693200124a83cf00570936af6ba1"
SRC_URI[wazuh_sqlite.sha256sum] = "1a3de2ef760cb478418a33d9cd46ecda2eb345b8eba7058825c18b68e1563855"
SRC_URI[wazuh_zlib.sha256sum] = "ff0450c9ba651150af25e701377c31fa0176dca26440b3ec6f74d370564bd1bb"
SRC_URI[wazuh_audit_userspace.sha256sum] = "3aebdcbe5eb381001436f3d123c120018865e047a1ec3b262c54edce92e0d512"
SRC_URI[wazuh_msgpack.sha256sum] = "1c208aa2479916623a667c935a7c29b891eb902522050e317d85a407e58b0ae9"
SRC_URI[wazuh_bzip2.sha256sum] = "c4d87657285e43c4f1880b277e9e5bafb61be2f437db2c3bd02278b05ed0d985"
SRC_URI[wazuh_nlohmann.sha256sum] = "d9142149637b83c3177b6c296b811ce623839d63a9b08288d2fc05631826ed7c"
SRC_URI[wazuh_googletest.sha256sum] = "a25de4b966d2820c86f4accd031b4e589167811ea2a7c58b7e95e876f76e796d"
SRC_URI[wazuh_libpcre2.sha256sum] = "bb5b5fb14f02c274edb723da1f858fdf435fbfa0260212b2dfdcdc5885f662aa"
SRC_URI[wazuh_libplist.sha256sum] = "836265edeaa875ff2379cb32c16e3e6f7972f860db3a2b06e6123f8942730c0a"
SRC_URI[wazuh_pacman.sha256sum] = "4837721e42163fb80f3e44563541e962addbad2284c31322d6deecab82020508"
SRC_URI[wazuh_libarchive.sha256sum] = "511431f9d2af2b78fa4a05f951250d6b325de16d3bcecae75eeb85db5ecbb6f8"
SRC_URI[wazuh_popt.sha256sum] = "119ad1ee04bffffd307fad9d6848e318f8fb0685c125fec2a23d19fa9528984b"
SRC_URI[wazuh_lua.sha256sum] = "df2c45687eeea3c9e77928d77d27353695928f91fc08b0f53b9669b77c6b8e31"
SRC_URI[wazuh_rpm.sha256sum] = "e10ba4cd4370d5e1e110c5d92a9d1bbfc9b6d68385916aaf45b836937d4ddc3d"
SRC_URI[wazuh_rocksdb.sha256sum] = "d5f8d045990d42d976cf1c95f180168a2a34c379010bc78310a025b87728f0e1"
SRC_URI[wazuh_lzma.sha256sum] = "837bc14d1989644a91817df507963f3fdcf21ca5c9b4da7cc1167a5590fd079d"
SRC_URI[wazuh_cpp_httplib.sha256sum] = "ecc9416a24afd11abb5491c336219546eaff1d4371d424a179bdf15936da7841"
SRC_URI[wazuh_benchmark.sha256sum] = "1fe7f1f744fb54ecdcec03d0e29bb35b4ed27239e0bf5c3018e2035b39129d1b"
SRC_URI[wazuh_libbpf_bootstrap.sha256sum] = "a0b1039b7b4f3a9f74dae8021e15497ae70afa7d2b51cdca90c01f2652e764e0"
SRC_URI[wazuh_dbus.sha256sum] = "35e26518ed1dafa616f9b1f8cc68b1f9d1451b4d0f258a6d52de601b9edb320e"
SRC_URI[wazuh_http_request.sha256sum] = "077bc60ab134566e2071a6beef40f05803cd2061c297e11dd48993d3b788d9a2"
