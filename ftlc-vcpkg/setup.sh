#!/bin/bash
# Runner setup: free disk, system packages of vcpkg's own CI image (without CUDA, ROCm, Azure), vcpkg, FTLC
set -eux
here=$(cd "$(dirname "$0")" && pwd); . "$here/versions.env"
sudo rm -rf /usr/share/dotnet /usr/local/lib/android /opt/ghc /usr/local/.ghcup /opt/hostedtoolcache/CodeQL /usr/share/swift /usr/local/share/boost
sudo mkdir -p /opt/sweep && sudo chown "$USER" /opt/sweep
git init -q /opt/sweep/vcpkg && cd /opt/sweep/vcpkg
git fetch -q --depth 1 https://github.com/microsoft/vcpkg "$VCPKG_REV" && git checkout -q FETCH_HEAD
sudo apt-get update -q
APT_PACKAGES=""
eval "$(python3 - <<'P'
import re
s=open('scripts/azure-pipelines/linux/provision-image.sh').read()
pk=[]
for m in re.finditer(r'APT_PACKAGES="([^"]*)"',s): pk+=m.group(1).replace('\\',' ').replace('$APT_PACKAGES',' ').split()
bad=re.compile(r'cuda|cublas|cudnn|cufft|curand|cusolver|cusparse|nccl|npp|nvfat|nvjit|nvjpeg|nvvm|gds-|cccl|rocm|azcopy|azure|powershell|libicu')
print('APT_PACKAGES="'+' '.join(dict.fromkeys(p for p in pk if not bad.search(p)))+'"')
P
)"
sudo DEBIAN_FRONTEND=noninteractive apt-get --no-install-recommends -y -q install $APT_PACKAGES >/tmp/apt.log 2>&1 || { tail -20 /tmp/apt.log; exit 1; }
./bootstrap-vcpkg.sh -disableMetrics
mkdir -p /opt/sweep/ftlc/bin
if [ -d "${FTLC_DIST:-/nonexistent}" ]; then cp "$FTLC_DIST/ftlc" /opt/sweep/ftlc/bin/ && chmod +x /opt/sweep/ftlc/bin/ftlc && /opt/sweep/ftlc/bin/ftlc --version; fi
gcc --version | head -1; cmake --version | head -1; df -h /opt/sweep; nproc
