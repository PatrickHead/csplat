#ifndef CSPL_LICENSE_TYPE_H
#define CSPL_LICENSE_TYPE_H

typedef enum cspl_license_type cspl_license_type;

enum cspl_license_type
{
  cspl_license_type_none = 0,      /**<  no license                  */
  cspl_license_type_GPL_v3,        /**<  GPL v3                      */
  cspl_license_type_LGPL_v3,       /**<  LGPL v3                     */
  cspl_license_type_USA_LGPL_v3,   /**<  US government + LGPL v3     */
  cspl_license_type_DoN_LGPL_v3,   /**<  US Dept. of Navy + LGPL v3  */
  cspl_license_type_public_domain  /**<  public domain, non-license  */
};

const char *cspl_license_type_to_string(cspl_license_type type);
cspl_license_type cspl_license_type_from_string(const char *s);

#endif // CSPL_LICENSE_TYPE_H
