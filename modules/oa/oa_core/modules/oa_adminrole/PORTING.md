# oa_adminrole: Backdrop port notes

Source: oa_core 7.x-2.92. Gives the `administrator` role every node
permission for each content type, and OG "administrator member" (all) /
"member" ("own") permissions for group content types, when types or modules
are added.

- Backdrop stores role permissions in config: the D7 direct
  `{role_permission}` writes are now `user_role_grant_permissions()`;
  `user_role_load_by_name()` → `user_role_load()`.
- `module_invoke(..., 'permission')` results are cast to arrays (some
  modules return NULL).
