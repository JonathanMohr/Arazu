from enum import Enum
from dataclasses import dataclass

from buildlogger import BuildLogger
from cache import BuildCache
from compileCommands import CompileCommands

import platform

class OS(Enum):
    Linux = "Linux"
    Windows = "Windows"
    macOS = "macOS"

    def __str__(self) -> str:
        return self.value

    @property
    def targetName(self) -> str:
        return self.value.lower()

    @property
    def pathName(self) -> str:
        return self.value.lower()

    @classmethod
    def from_target(cls, s: str) -> "OS":
        for member in cls:
            if member.value.lower() == s.lower():
                return member
        raise ValueError(f"{s!r} is not a valid os")

    @classmethod
    def from_string(cls, s: str) -> "OS":
        for member in cls:
            if member.value.lower() == s.lower():
                return member
        raise ValueError(f"{s!r} is not a valid os")

    @classmethod
    def host(cls) -> "OS":
        uname = platform.system().lower()
        match uname:
            case "windows": return OS.Windows
            case "darwin": return OS.macOS
            case "linux": return OS.Linux
            case _:
                raise RuntimeError("Could not get host OS")

class Architecture(Enum):
    x86_64 = ("x86-64", "x86_64")
    arm64 = ("ARM64", "arm64")

    def __str__(self) -> str:
        return self.value[0]

    @property
    def targetName(self) -> str:
        return self.value[1]

    @property
    def pathName(self) -> str:
        return self.value[0].lower()

    @classmethod
    def from_target(cls, s: str) -> "Architecture":
        for member in cls:
            if member.value[1].lower() == s.lower():
                return member
        raise ValueError(f"{s!r} is not a valid architecture")

    @classmethod
    def from_string(cls, s: str) -> "Architecture":
        for member in cls:
            if member.value[0].lower() == s.lower():
                return member
        raise ValueError(f"{s!r} is not a valid architecture")

    @classmethod
    def host(cls) -> "Architecture":
        arch = platform.machine().lower()
        match arch:
            case "x86_64" | "amd64":
                return Architecture.x86_64
            case "arm64" | "aarch64":
                return Architecture.arm64
            case _:
                raise RuntimeError("Could not get host architecture")


class Target(Enum):
    Linux_x86_64 = (OS.Linux, Architecture.x86_64)
    Linux_arm64 = (OS.Linux, Architecture.arm64)
    Windows_x86_64 = (OS.Windows, Architecture.x86_64)
    Windows_arm64 = (OS.Windows, Architecture.arm64)
    macOS_x86_64 = (OS.macOS, Architecture.x86_64)
    macOS_arm64 = (OS.macOS, Architecture.arm64)

    @property
    def os(self) -> OS:
        return self.value[0]

    @property
    def architecture(self) -> Architecture:
        return self.value[1]

    @property
    def name(self) -> str:
        return f"{self.os} {self.architecture}"

    @property
    def targetName(self) -> str:
        return f"{self.os.targetName}-{self.architecture.targetName}"

    @property
    def pathName(self) -> str:
        return f"{self.os.pathName}-{self.architecture.pathName}"

    def __str__(self) -> str:
        return self.targetName

    @classmethod
    def from_string(cls, s: str) -> "Target":
        os, _, arch = s.partition("-")
        return cls((OS.from_target(os), Architecture.from_target(arch)))

    @classmethod
    def Host(cls) -> "Target":
        return cls((OS.host(), Architecture.host()))


class OPTIMIZATION(Enum):
    NONE = 1
    SPEED = 2
    SIZE = 3

class PORTABILITY(Enum):
    MACHINE = 1
    PORTABLE = 2

class LINKING(Enum):
    STATIC = 1
    DYNAMIC = 2


class HOST(Enum):
    HOSTED = 1
    FREESTANDING = 2

@dataclass()
class BuildMode:
    target: Target

    werror: bool

    lto: bool

    pic: bool
    hidden: bool

    optimization: OPTIMIZATION
    portability: PORTABILITY
    linking: LINKING
    
    assertions: bool
    sanitizers: bool
    debuginfo: bool

    host: HOST

    sysroot: str | None

    project_root: str

@dataclass()
class BuildContext:
    logger: BuildLogger
    buildCache: BuildCache
    compileCommands: CompileCommands
