# Wazuh dependency bundle version used by Wazuh 4.14.7.
#
# Keep these archives aligned with DEPS_VERSION in the upstream src/Makefile.
# They are the same precompiled Arm dependencies downloaded by upstream's
# `make deps TARGET=agent`, but fetching them through BitBake
# makes the build reproducible, mirrorable and usable with BB_NO_NETWORK.

WAZUH_DEPS_VERSION = "54"
WAZUH_DEPS_ARCH = "arm32"
WAZUH_DEPS_ARCH:aarch64 = "aarch64"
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

# Checksums differ because these are architecture-specific upstream bundles.
# Store them as a name/checksum map and expose them as SRC_URI checksum flags
# during parsing.  TARGET_ARCH is part of OVERRIDES, so BitBake selects exactly
# one of these two maps.
WAZUH_DEPS_SHA256:arm = " \
    wazuh_cjson=dc4269bc72b7fea42acb86e39e59c1826a429d93c93fc12a6e5289004cea208e \
    wazuh_curl=85bb0fc7e7da7f36216e92560919e56142292e75af9bdc7a9fc452aca9f1a98d \
    wazuh_libdb=63b9db7479c3fe568deae887efce68e141969a48c4b894e0f8da2f87c472a07c \
    wazuh_libffi=01a309388b887c74fb2402540b465520621488972db0e5cbc9c51ccf110ca084 \
    wazuh_libyaml=ad5c2df3ce40be31b16eddeb2f9d78cd3b5b799b139bc4ef3971d3175e7f3541 \
    wazuh_openssl=0bf974ab26c0aa51d03a26cb217c18cdc87a7d52112ef3fa7faf271350d06f62 \
    wazuh_procps=0188f333618095d1bdaf6c9fe35d85b2750d519c4d15e2e3867d4b8e85da0b42 \
    wazuh_sqlite=a3580d5b3dc828856eae43f7bde9587d07dee8a7708a5fc8466eff7dd6702827 \
    wazuh_zlib=8253f63c577f404d8d114d895bbda78da3bfefcbaf65a1156e35ac9bfa891faf \
    wazuh_audit_userspace=127e75b5df6a8c09b55d596f0154ec72b4192ef705a5139eae74c0f31856bee2 \
    wazuh_msgpack=4516d8dfd04ae2ae2cbf8970a685306b90d77ce38230fadddfe630aa35bdce69 \
    wazuh_bzip2=b8d570d765f0136f2ac799a40d76d1e211410f44396d27e5e692d49bf78cedda \
    wazuh_nlohmann=7006dd04a2a582cae94a66c0ab74b566be1c2832943ca74947bc139536171604 \
    wazuh_googletest=72483989845ac43d267b34341e25bc3652ba9416d32dc7bccceb2b9709daf117 \
    wazuh_libpcre2=7be611e5ee14c62f6b2a867a811c856c0ee108c07845c092beef2244da079b03 \
    wazuh_libplist=179db5ffeb2ac3108a0cf545ae6a5ecad87162ff0d4bf885c0eb918209f01741 \
    wazuh_pacman=bd28ed8bfc727cc8a3783254d1762baebe8accc90f318edde7d8cfa7c2c47c8f \
    wazuh_libarchive=f19b5764249d11838daea53a66dbcbdcc9c67860ad934f7ae9666379d0bf0df4 \
    wazuh_popt=8bfef80b37dfce7887626dbeca642c1d3d6f891e293c404e80d39fbee176fe5c \
    wazuh_lua=e6d8a5615504ec9c7bb74f759e55bbbe9dc981c20c44b42895618c6c9f126556 \
    wazuh_rpm=237c50c07bc6fb239ef5e6dc80bc19cf59ef5a82abf5d3be6ec5d6cf45c8e338 \
    wazuh_rocksdb=bb6800c9ae4e5a8c44e9a7d0d02c9ac9aea63de861318211270f781329387f3a \
    wazuh_lzma=790357d43c057007b253962391caf620a41f2c217a51645319edeca15b58d56c \
    wazuh_cpp_httplib=fe3cc19a88b4ef4cb4a9f65f49fdb979aded291f892a4f73430564385ef3e0d7 \
    wazuh_benchmark=828f6317581e748ef9d1fcd0229fd8805f708af27e09da03460f71d0db8592a4 \
    wazuh_libbpf_bootstrap=ce376fae595789b751e8e8405b45152981357676b84ea68e7eb7673a8fe77dce \
    wazuh_dbus=2cb0965716168c3b0648e737da1f019e13220464cf308484d87ff9e247867963 \
"

WAZUH_DEPS_SHA256:aarch64 = " \
    wazuh_cjson=8f0fd761a1577e8509c07733093752d80f9910d095e678519e53eaf796550ac1 \
    wazuh_curl=514823a4920f2aa023cc96610a44df995f4ff7717fd111138b67b191d01b34df \
    wazuh_libdb=20e126646eb9202139c60aecf73a15e070f192370df3642fe7e7af0805c91145 \
    wazuh_libffi=26512d2d961662646688c20afd20647d92264c4f44f6e47805d879e956247773 \
    wazuh_libyaml=c5cdb62647c74d27419b6168828e01763dc8c4284900c4a3a2d78e1f43fbb773 \
    wazuh_openssl=998798af5e72491160c29d9623a3456545fbc4db926a34759e9a2f246655d93e \
    wazuh_procps=30607ec6440dddac93ca9d45e93097fe0be2693200124a83cf00570936af6ba1 \
    wazuh_sqlite=1a3de2ef760cb478418a33d9cd46ecda2eb345b8eba7058825c18b68e1563855 \
    wazuh_zlib=ff0450c9ba651150af25e701377c31fa0176dca26440b3ec6f74d370564bd1bb \
    wazuh_audit_userspace=3aebdcbe5eb381001436f3d123c120018865e047a1ec3b262c54edce92e0d512 \
    wazuh_msgpack=1c208aa2479916623a667c935a7c29b891eb902522050e317d85a407e58b0ae9 \
    wazuh_bzip2=c4d87657285e43c4f1880b277e9e5bafb61be2f437db2c3bd02278b05ed0d985 \
    wazuh_nlohmann=d9142149637b83c3177b6c296b811ce623839d63a9b08288d2fc05631826ed7c \
    wazuh_googletest=a25de4b966d2820c86f4accd031b4e589167811ea2a7c58b7e95e876f76e796d \
    wazuh_libpcre2=bb5b5fb14f02c274edb723da1f858fdf435fbfa0260212b2dfdcdc5885f662aa \
    wazuh_libplist=836265edeaa875ff2379cb32c16e3e6f7972f860db3a2b06e6123f8942730c0a \
    wazuh_pacman=4837721e42163fb80f3e44563541e962addbad2284c31322d6deecab82020508 \
    wazuh_libarchive=511431f9d2af2b78fa4a05f951250d6b325de16d3bcecae75eeb85db5ecbb6f8 \
    wazuh_popt=119ad1ee04bffffd307fad9d6848e318f8fb0685c125fec2a23d19fa9528984b \
    wazuh_lua=df2c45687eeea3c9e77928d77d27353695928f91fc08b0f53b9669b77c6b8e31 \
    wazuh_rpm=e10ba4cd4370d5e1e110c5d92a9d1bbfc9b6d68385916aaf45b836937d4ddc3d \
    wazuh_rocksdb=d5f8d045990d42d976cf1c95f180168a2a34c379010bc78310a025b87728f0e1 \
    wazuh_lzma=837bc14d1989644a91817df507963f3fdcf21ca5c9b4da7cc1167a5590fd079d \
    wazuh_cpp_httplib=ecc9416a24afd11abb5491c336219546eaff1d4371d424a179bdf15936da7841 \
    wazuh_benchmark=1fe7f1f744fb54ecdcec03d0e29bb35b4ed27239e0bf5c3018e2035b39129d1b \
    wazuh_libbpf_bootstrap=a0b1039b7b4f3a9f74dae8021e15497ae70afa7d2b51cdca90c01f2652e764e0 \
    wazuh_dbus=35e26518ed1dafa616f9b1f8cc68b1f9d1451b4d0f258a6d52de601b9edb320e \
"

python __anonymous() {
    for entry in (d.getVar("WAZUH_DEPS_SHA256") or "").split():
        name, checksum = entry.split("=", 1)
        d.setVarFlag("SRC_URI", "%s.sha256sum" % name, checksum)
}

SRC_URI[wazuh_http_request.sha256sum] = "077bc60ab134566e2071a6beef40f05803cd2061c297e11dd48993d3b788d9a2"
