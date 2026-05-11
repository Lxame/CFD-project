import json
import re

# get params
settings_path = '/home/matvey/repos/QtCFDProj/settings.json'
try:
    with open(settings_path, 'r') as file:
        data = json.load(file)

        fluid_params = data["fluid_params"]
        U = float(fluid_params["U"])

        geom_params = data["geom_params"]
        D = float(geom_params["D"])
        segments = int(geom_params["segments"])
    pass
except Exception as e:
  print(e)

# constants
Cu = 0.09
I = 0.05

# values
k = 1.5 * pow(U * I, 2)
lm = 0.1 * (D / segments) / 1000
epsilon = pow(Cu, 0.75) * pow(k, 1.5) / lm
omega = pow(Cu, -0.25) * pow(k, 0.5) / lm
v2 = 2 / 3 * k

def replace_params(file_path, value, str):
    with open (file_path, 'r') as f:
        old_data = f.read()

    new_data = re.sub(rf'{str} [\d.]+;', f'{str} {value:.4f};', old_data)

    with open (file_path, 'w') as f:
        f.write(new_data)

    print(file_path, value)

replace_params('0/epsilon', epsilon, 'epsilon')
replace_params('0/k',       k,       'k')
replace_params('0/omega',   omega,   'omega')
replace_params('0/U',       U,       'Ux')
replace_params('0/v2',      v2,      'v2')
