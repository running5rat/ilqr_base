import os
import time
from math import ceil
from pathlib import Path

import psutil
import requests

try:
    from loguru import logger
except ImportError:
    import logging
    format = "%(asctime)s.%(msecs)03d | %(levelname)s |%(name)s:%(funcName)s|%(filename)s:%(lineno)d - %(message)s"
    logger = logging.getLogger("build_tools")
    logging.basicConfig(level=logging.DEBUG, format=format, datefmt="%Y-%m-%d %H:%M:%S")

SCRIPT_DIR = Path(__file__).resolve().parent

CPU_ALLOCATION_SERVER_URL = os.environ.get("CPU_ALLOCATION_SERVER_URL", None)
# CPU_ALLOCATION_SERVER_URL: http://172.17.0.1:8080/api/v1

MINIMUM_DEFAULT_COMPILE_CPU_LIMIT=8
GAEA_COMPILE_CPU_LIMIT=os.environ.get("GAEA_COMPILE_CPU_LIMIT", MINIMUM_DEFAULT_COMPILE_CPU_LIMIT)

def determine_compile_cpus_by_host_resource():
    total_cpu_cores = os.cpu_count()
    interval= 1
    cpu_usage = psutil.cpu_percent(interval=interval, percpu=True)
    available_cpu_cores = sum([1 for cpu in cpu_usage if cpu < 50])
    if available_cpu_cores < MINIMUM_DEFAULT_COMPILE_CPU_LIMIT:
        return available_cpu_cores - 1

    usage_factor = 0.8
    compile_cpu_cores = ceil(available_cpu_cores * usage_factor)
    if compile_cpu_cores < MINIMUM_DEFAULT_COMPILE_CPU_LIMIT:
        return MINIMUM_DEFAULT_COMPILE_CPU_LIMIT
    else:
        return compile_cpu_cores

def update_compile_cpu_limit():
    if not os.environ.get("CI_JOB_ID") or not CPU_ALLOCATION_SERVER_URL:
        logger.info(f"CI_JOB_ID or CPU_ALLOCATION_SERVER_URL not found {CPU_ALLOCATION_SERVER_URL}")
        raise Exception(f"CI_JOB_ID or CPU_ALLOCATION_SERVER_URL({CPU_ALLOCATION_SERVER_URL}) not found")
    
    ci_job_id = os.environ.get("CI_JOB_ID")
    # test url is reachable
    try:
        res = requests.head(CPU_ALLOCATION_SERVER_URL)
    except requests.exceptions.RequestException as e:
        logger.error(f"Failed to connect to {CPU_ALLOCATION_SERVER_URL}, {e}")
        raise Exception(f"Failed to connect to {CPU_ALLOCATION_SERVER_URL}")

    # http://localhost:8080/api/v1/allocate_cpu\?job_id\=$CI_JOB_ID\&max_cores\=$GITLAB_RUNNER_CPU_CORES)
    needed_cores = os.environ.get("GITLAB_RUNNER_CPU_CORES", 32)
    time_to_wait = 15 * 60
    current_time = time.time()
    while time.time() - current_time < time_to_wait:
        try:
            res = requests.get(f"{CPU_ALLOCATION_SERVER_URL}/allocate_cpu?job_id={ci_job_id}&max_cores={needed_cores}")
            if res.status_code != 200:
                continue
            data = res.json()
            assert "allocated_cores" in data, "allocated_cores not found"
            allocated_cores = data["allocated_cores"]
            logger.info(f"Allocated cores: {allocated_cores} for job {ci_job_id}")
            return allocated_cores
        except Exception as e:
            logger.exception(f"Failed to connect to {CPU_ALLOCATION_SERVER_URL}")
            raise Exception(f"Failed to query {CPU_ALLOCATION_SERVER_URL}")
    logger.error(f"Timeout to get allocated cores for job {ci_job_id}")
    raise Exception(f"Timeout to get allocated cores for job {ci_job_id}")

def determin_compile_cpus():

    if not os.environ.get("CI_JOB_ID"):
        cpu_cores = determine_compile_cpus_by_host_resource()
        logger.info(f"determin to use {cpu_cores} cpus to compile due to host resource")
        return cpu_cores

    allocated_cores = update_compile_cpu_limit()
    if allocated_cores > 0:
        logger.info(f"determin to use {allocated_cores} cpus to compile due to allocate cpu server")
        return allocated_cores
    else:
        logger.info(f"determin to use default {MINIMUM_DEFAULT_COMPILE_CPU_LIMIT} cpu to compile")
        return MINIMUM_DEFAULT_COMPILE_CPU_LIMIT
    
    
    
def get_cpu_cores(env_file, key):
    # env_file = SCRIPT_DIR / ".env.compile_cpu_cores"
    def dump_to_env(key, value):
        # if key in os.environ: update it
        # else: append it
        lines = []
        if os.path.exists(env_file):
            env_text = ""
            with open(env_file, "r") as f:
                env_text = f.read()
            lines = env_text.split("\n")
        for i, line in enumerate(lines):
            if line.startswith(key):
                lines[i] = f"{key}={value}"
                break
        else:
            lines.append(f"{key}={value}")
        with open(env_file, "w") as f:
            f.write("\n".join(lines))
    
    if not os.environ.get("GAEA_QUICKER_BUILD", False):
        dump_to_env(key, GAEA_COMPILE_CPU_LIMIT)
        return 
    
    cpu_cores = determin_compile_cpus()
    dump_to_env(key, cpu_cores)
    