import os
import sys
import json
import re

# get params
script_dir = os.path.dirname(os.path.abspath(__file__))
settings_path = script_dir.rsplit('/', 1)[0] + '/settings.json'
try:
    with open(settings_path, 'r') as file:
        data = json.load(file)

        fluid_params = data["fluid_params"]
        U = float(fluid_params["U"])
        nu = float(fluid_params["nu"])
        RASModel = fluid_params["RASModel"]

        geom_params = data["geom_params"]
        D = float(geom_params["D"]) / 1000
    pass
except Exception as e:
  print(e)
  sys.exit(1)

# constants
Cu = 0.09

# values
Re = U * D / nu
I = 0.16 * pow(Re, -0.125)
k = 1.5 * pow(U * I, 2)
l = 0.07 * D
epsilon = pow(Cu, 0.75) * pow(k, 1.5) / l
omega = pow(k, 0.5) / (pow(Cu, 0.25) * l)
v2 = 2 / 3 * k

def replace_params(file_path, value, str):
    with open (script_dir + "/" + file_path, 'r') as f:
        old_data = f.read()

    formated_value = f'{value:.10f}'.rstrip('0').rstrip('.')
    new_data = re.sub(rf'{str} [\d.]+;', f'{str} {formated_value};', old_data)

    with open (script_dir + "/" + file_path, 'w') as f:
        f.write(new_data)

    print(file_path, value)

# replace params
replace_params('0/epsilon', epsilon, 'epsilon')
replace_params('0/k',       k,       'k')
replace_params('0/omega',   omega,   'omega')
replace_params('0/U',       U,       'Ux')
replace_params('0/v2',      v2,      'v2')

# replace RAS model
with open (script_dir + "/constant/momentumTransport", 'r') as f:
    old_data = f.read()

pattern = r'(model\s+)\S+\s*;'
replacement = rf'\g<1>{RASModel};'
new_data = re.sub(pattern, replacement, old_data)

with open (script_dir + "/constant/momentumTransport", 'w') as f:
    f.write(new_data)
