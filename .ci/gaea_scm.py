#!/usr/bin/python3
import re
import subprocess
from dataclasses import dataclass

import setuptools_scm
from setuptools_scm import trace
from setuptools_scm.version import Configuration, ScmVersion
from packaging import version as pkg_version_
START_VERSION = "0.0.0"
TAG_REGEX = r"""^(?P<prefix>v|V|BL|bl)?(?P<version>\d+(?:\.\d+){1,2}(?P<ver_suffix>-?(alpha|beta|rc|a|b)[0-9]*)?)[\+\-]?(?P<suffix>.*)?$"""

GIT_DESCRIBE_COMMANDS = [
    "git",
    "describe",
    "--dirty",
    "--tags",
    "--long",
    "--match",
    "[vVbB]?*",
]

@dataclass
class GaeaVersion:
    version: str
    commit: str
    # repo is dirty or not
    is_dirty: bool
    # production artifact or devel artifact
    is_production: bool
    # build optimization level
    optimization_build: str
    tag: str = None
    

# enable trace log： export SETUPTOOLS_SCM_DEBUG=1
class GaeaScm:

    def __init__(self, tag_regex=TAG_REGEX, start_version=START_VERSION):
        self.tag_regex = tag_regex
        self.start_version = start_version


    def version_scheme(self, version: ScmVersion):
        # control format of version str: 
        commit = version.node[1:1+7]
        release_tag_semver = version.tag.release if version.tag.base_version != "0.0" else None
        
        trace(f"[version_scheme] release_tag_semver: {release_tag_semver} {bool(release_tag_semver)} {version.distance}")
        # 打了tag的commit
        if release_tag_semver:
            context = self.format_tag_semver_version(version)
            trace(f"[version_scheme][strategy] release tag commit {context}")
            if version.dirty or version.distance:
                context += f"+{commit}"
            return context
        
        # 无法获取tag
        if  not release_tag_semver:
            trace("[version_scheme][strategy] non-release commit")
            return f"{self.start_version}+{commit}"
        
        assert False, "should not reach here"
    
    def local_scheme(self, version: ScmVersion):
        # control of version scheme
        # NOTICE: doesn't consider untracked files to be dirty
        if version.dirty:
            return f".{self.get_localtime()}"
        else:
            return ""

    def get_localtime(self):
        from datetime import datetime
        return datetime.now().strftime("%Y%m%d%H%M%S")

    def format_tag_semver_version(self,version: ScmVersion):
        import subprocess
        
        # get describe tag
        # tag_cmd = ["git", "describe",  "--tags"]
        tag_cmd = GIT_DESCRIBE_COMMANDS
        result = subprocess.run(tag_cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,text=True)
        tag = result.stdout.strip()
        tag = tag.rstrip("-dirty")
        if len(tag) == 0:
            return ""
        if tag.count("-") == 3:
            # v1.1.1-alpha-1-g1234567
            tag = tag[:tag.rfind("-")]
            tag = tag[:tag.rfind("-")]
        elif tag.count("-") == 2:
            # v1.1.1-1-g1234567
            tag = tag[:tag.rfind("-")]
            tag = tag[:tag.rfind("-")]
        elif tag.count("-") > 3:
            raise Exception("unknown tag format")
        else:
            pass
            # v1.1.1
            # v1.1.1-a1
            
        # list all tags contains this tag
        tags_cmd = ["git", "tag", "--points-at", tag]

        result = subprocess.run(tags_cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,text=True)
        tags = result.stdout.strip().split("\n")
        if len(tags) == 0:
            return ""
        
        # filter out invalid tags
        tags_dict = {}
        for tag in tags:
            tag_matched = re.match(TAG_REGEX,tag)
            if tag_matched:
                version_str = tag_matched.group("version")
                tags_dict[pkg_version_.parse(version_str)] = tag
        
        # get the max version
        versions = list(tags_dict.keys())
        versions.sort(reverse=True)
        if len(versions) == 0:
            return ""
        tag = tags_dict[versions[0]]
        return tag

    def get_version(self) -> GaeaVersion:
        config = Configuration(
            tag_regex=self.tag_regex, git_describe_command=GIT_DESCRIBE_COMMANDS,
            local_scheme=self.local_scheme, version_scheme=self.version_scheme)
        version_obj = setuptools_scm._do_parse(config)
        assert version_obj is not None
        
        version_string = setuptools_scm.format_version(
            version_obj,
            version_scheme=config.version_scheme,
            local_scheme=config.local_scheme,
        )        
        is_dirty = version_obj.dirty
        is_production = not version_obj.distance
        
        commit = version_obj.node[1:1+7] 
        commit += ".dirty" if is_dirty else ""
        if not version_obj.distance:
            tag = self.format_tag_semver_version(version_obj)
        else:
            tag = ""
        
        # TODO: get build optimization level
        optimization_build = "devel"

        return GaeaVersion(version=version_string, commit=commit, is_dirty=is_dirty, is_production=is_production, optimization_build=optimization_build, tag=tag)

def get_scm_version():
    gaea_scm = GaeaScm()
    return gaea_scm.get_version()


if __name__ == "__main__":
    import argparse
    paser = argparse.ArgumentParser()
    paser.add_argument(
        "--get_commit", "-c", action="store_true", help="get commit of current version"
    )
    paser.add_argument(
        "--is_dirty", "-d", action="store_true", help="get dirty of current version"
    )
    paser.add_argument(
        "--get_tag", "-t", action="store_true", help="get tag of current version"
    )
    paser.add_argument(
        "--get_version", "-v", action="store_true", help="get version of current version"
    )

    args = paser.parse_args()
    
    
    gaea_scm = GaeaScm()
    version = gaea_scm.get_version()
    if args.get_commit:
        print(version.commit)
    elif args.is_dirty:
        if version.is_dirty:
            exit(1)
        else:
            exit(0)
    elif args.get_tag:
        print(version.tag)
    elif args.get_version:
        print(version.version)
    else:
        raise Exception("unknown args")
    