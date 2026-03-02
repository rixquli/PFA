/******************************************************/
/* Program to run and test the integration functions. */
/* Creation date: 31 July, 2025                       */
/******************************************************/

#include "pfa.h"

/* Code here anything you want to test your pfa functions and to show your numerical results */
int main()
{
  if (!init_integration("simpson", 0.001))
  {
    fprintf(stderr, "init_integration failed\n");
    return 2;
  }
  double expected_phi0 = 0.398942280401433;
  double expected_PHI0 = 0.5;

  printf("\n╔══════════════ PFA Tests ══════════════\n");

  double v_phi0 = phi(0);
  printf("║ phi(0): valeur calculée = %.15g, valeur obtenue = %.15g\n", v_phi0, expected_phi0);
  double v_PHI0 = PHI(0);
  printf("║ PHI(0): valeur calculée = %.15g, valeur obtenue = %.15g\n", v_PHI0, expected_PHI0);

  Option opt;
  opt.T = 0;
  opt.mu = 0;
  opt.sig = 0;

  opt.type = CALL;
  opt.S0 = 100;
  opt.K = 90;
  double c = optionPrice(&opt);
  printf("║ optionPrice CALL T=0: valeur calculée = %.15g, valeur obtenue = 10\n", c);

  opt.type = PUT;
  opt.S0 = 80;
  opt.K = 90;
  double p = optionPrice(&opt);
  printf("║ optionPrice PUT  T=0: valeur calculée = %.15g, valeur obtenue = 10\n", p);

  InsuredClient client;
  double p_arr[3] = {0.2, 0.5, 0.3};
  client.m = 0;
  client.s = 1;
  client.p = p_arr;

  double pdf_x1 = clientPDF_X(&client, 1);
  double cdf_x1 = clientCDF_X(&client, 1);
  printf("║ clientPDF_X(1): valeur calculée = %.15g, valeur obtenue = %.15g\n", pdf_x1, expected_phi0);
  printf("║ clientCDF_X(1): valeur calculée = %.15g, valeur obtenue = 0.5\n", cdf_x1);

  double cdf_S0 = clientCDF_S(&client, 0);
  printf("║ clientCDF_S(0): valeur calculée = %.15g, valeur obtenue = %.15g\n", cdf_S0, p_arr[0]);

  printf("╚════════════════════════════════════════\n\n");
  return 0;
}
